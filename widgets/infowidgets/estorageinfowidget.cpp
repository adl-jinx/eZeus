#include "estorageinfowidget.h"

#include "engine/egameboard.h"

#include "elanguage.h"

#include <array>
#include <algorithm>

class eResourceStorageStack : public eWidget {
public:
    using eWidget::eWidget;

    void initialize(eStorageBuilding* const stor,
                    const std::vector<eResourceType>& types,
                    const eResourceType get,
                    const eResourceType empty,
                    const eResourceType accept,
                    std::map<eResourceType, eSwitchButton*>& buttons,
                    std::map<eResourceType, eSpinBox*>& spinBoxes,
                    const std::map<eResourceType, int>& maxCount,
                    const eAction& changed) {
        auto& board = stor->getBoard();

        const auto countW = new eWidget(window());
        const auto iconsW = new eWidget(window());
        const auto namesW = new eWidget(window());
        const auto buttonsW = new eWidget(window());
        const auto spinsW = new eWidget(window());

        const auto res = resolution();
        const double mult = res.multiplier();
        const int rowHeight = mult*(types.size() > 10 ? 20 : 23);
        const int countWidth = mult*25;
        const int iconsWidth = mult*40;
        const int namesWidth = mult*120;
        const int buttonsWidth = mult*160;
        const int spinsWidth = mult*90;

        buttonsW->setWidth(namesWidth);

        for(const auto type : types) {
            const auto count = new eLabel(window());
            count->setSmallFontSize();
            const int c = stor->count(type);
            count->setText(std::to_string(c));
            count->fitContent();
            count->setHeight(rowHeight);

            const auto icon = new eLabel(window());
            const auto tex = eResourceTypeHelpers::icon(
                                 res.uiScale(), type);
            icon->setTexture(tex);
            icon->fitContent();
            icon->setHeight(rowHeight);
            icon->setVisible(c > 0);

            const auto nameStr = eResourceTypeHelpers::typeName(type);
            eLabel* n = nullptr;
            if(board.editorMode()) {
                const auto button = new eButton(window());
                button->setPressAction([stor, type, count, icon]() {
                    stor->add(type, 1);
                    const int c = stor->count(type);
                    count->setText(std::to_string(c));
                    icon->setVisible(c > 0);
                });
                n = button;
            } else {
                n = new eLabel(window());
            }
            n->setSmallFontSize();
            n->setText(nameStr);
            n->fitContent();
            n->setHeight(rowHeight);

            const auto b = new eSwitchButton(window());
            b->setUnderline(false);

            b->setSwitchAction([b, changed](const int i) {
                if(i == 0 || i == 3) {
                    b->setDarkFontColor();
                } else {
                    b->setLightFontColor();
                }
                changed();
            });

            b->setSmallFontSize();
            b->addValue(eLanguage::zeusText(130, 1)); // don't accept
            b->addValue(eLanguage::zeusText(130, 0)); // accept
            b->addValue(eLanguage::zeusText(130, 2)); // get
            b->addValue(eLanguage::zeusText(130, 3)); // empty
            b->fitContent();
            b->setHeight(rowHeight);

            buttons[type] = b;

            const auto s = new eSpinBox(window());
            s->setHeight(rowHeight);
            s->setWidth(spinsWidth);
            s->initialize(changed);
            s->label()->setSmallFontSize();
            const int space = stor->spaceCount();
            if(type == eResourceType::sculpture) {
                s->setRange(0, space);
            } else {
                s->setRange(0, 4*space);
                s->setIncrement(4);
            }
            s->setValue(maxCount.at(type));

            spinBoxes[type] = s;

            countW->addWidget(count);
            iconsW->addWidget(icon);
            namesW->addWidget(n);
            buttonsW->addWidget(b);
            spinsW->addWidget(s);

            icon->align(eAlignment::left);
            n->align(eAlignment::left);
            b->align(eAlignment::hcenter);

            if(static_cast<bool>(get & type)) {
                b->setValue(2);
            } else if(static_cast<bool>(empty & type)) {
                b->setValue(3);
                b->setDarkFontColor();
            } else if(static_cast<bool>(accept & type)) {
                b->setValue(1);
            } else {
                b->setValue(0);
                b->setDarkFontColor();
            }
        }

        {
            const auto b = new eFramedButton(window());
            b->setUnderline(false);
            b->setSmallFontSize();
            b->setText(eLanguage::zeusText(130, 1));
            b->setDarkFontColor();
            buttonsW->addWidget(b);
            const auto it = buttons.begin();
            const auto b0 = it->second;
            const int w = b0->width();
            const int h = b0->height();
            b->resize(w, h);
            b->align(eAlignment::hcenter);

            b->setPressAction([changed, buttons]() {
                for(const auto it : buttons) {
                    const auto b = it.second;
                    b->setValue(0);
                    b->setDarkFontColor();
                }
                changed();
            });
        }

        countW->stackVertically();
        iconsW->stackVertically();
        namesW->stackVertically();
        buttonsW->stackVertically();
        spinsW->stackVertically();

        const int h = types.size()*rowHeight;
        countW->setHeight(h);
        iconsW->setHeight(h);
        namesW->setHeight(h);
        const int bh = h + rowHeight;
        buttonsW->setHeight(bh);
        spinsW->setHeight(h);

        countW->setWidth(countWidth);
        iconsW->setWidth(iconsWidth);
        namesW->setWidth(namesWidth);
        buttonsW->setWidth(buttonsWidth);
        spinsW->setWidth(spinsWidth);

        addWidget(countW);
        addWidget(iconsW);
        addWidget(namesW);
        addWidget(buttonsW);
        addWidget(spinsW);

        stackHorizontally();
        setNoPadding();
        fitContent();
    }
};

// This view reads the batch ledger, including overflow stock. Opening the
// information window uses the game's existing simulation pause behavior.
class eGranaryFreshness : public eWidget {
    struct Row {
        eResourceType type;
        eLabel *amount, *fresh, *days, *loss;
    };
    const eStorageBuilding* mStorage;
    std::vector<Row> mRows;

    eLabel* cell(const std::string& text, int x, int y, int w,
                 const std::string& tip = {}) {
        const double scale = resolution().multiplier();
        auto* label = new eLabel(text, window());
        label->setFontSize(int(13*scale));
        label->resize(int(w*scale), int(25*scale));
        label->move(int(x*scale), int(y*scale));
        label->setTooltip(tip);
        int tw, th;
        label->textureSize(tw, th);
        if(tw > label->width()) label->setFontSize(std::max(8, int(13*scale*label->width()/tw)));
        addWidget(label);
        return label;
    }
    void paintEvent(ePainter&) override {
        for(const auto& row : mRows) {
            const auto stats = mStorage->foodStock().freshness(row.type);
            row.amount->setText(std::to_string(stats.amount));
            const bool stable = stats.daysLeft < 0;
            row.fresh->setText(stats.amount ? (stable ? "Stable" : std::to_string(stats.percent)+"%") : "-");
            row.days->setText(!stats.amount ? "-" : stats.paused ? "Paused" : stable ? "-" : std::to_string(stats.daysLeft));
            row.loss->setText(std::to_string(stats.expiring));
            const auto color = stats.expiring ? eFontColor::yellow : eFontColor::light;
            if(row.loss->fontColor() != color) row.loss->setFontColor(color);
            if(row.days->fontColor() != color) row.days->setFontColor(color);
        }

    }
public:
    eGranaryFreshness(eMainWindow* window, const eStorageBuilding* storage) :
        eWidget(window), mStorage(storage) {
        cell("Food", 0, 0, 112);
        cell("Stock", 112, 0, 45, "Includes overflow stock. Units match the storage orders.");
        cell("Fresh", 157, 0, 73, "Average shelf life remaining, weighted by batch size. Stable means unlimited shelf life.");
        cell("Days left", 230, 0, 85, "Days until the oldest batch expires. Paused means spoilage is disabled.");
        cell("30d loss", 315, 0, 100, "Units due to expire in the next 30 game days if left unused. Yellow marks stock at risk.");
        const auto types = eResourceTypeHelpers::extractResourceTypes(storage->canAccept());
        int y = 31;
        for(const auto type : types) {
            auto* name = cell(eResourceTypeHelpers::typeName(type), 0, y, 112);
            name->setTextAlignment(eAlignment::left | eAlignment::vcenter);
            name->setTooltip(eResourceTypeHelpers::typeName(type));
            int tw, th;
            name->textureSize(tw, th);
            if(tw > name->width()) name->setFontSize(std::max(8, int(13*resolution().multiplier()*name->width()/tw)));
            mRows.push_back({type, cell("", 112, y, 45), cell("", 157, y, 73),
                            cell("", 230, y, 85), cell("", 315, y, 100)});
            y += 22;
        }
        cell("Fresh = average remaining shelf life. Oldest batches go first.", 0, y+5, 415);
        cell("Projected losses assume no deliveries or consumption.", 0, y+30, 415);
        resize(int(415*resolution().multiplier()), int((y+55)*resolution().multiplier()));
    }
};

eStorageInfoWidget::eStorageInfoWidget(
        eMainWindow* const window, eMainWidget* const mw) :
    eEmployingBuildingInfoWidget(window, mw, true, false) {}

void eStorageInfoWidget::initialize(eStorageBuilding* const stor) {
    const auto title = eBuilding::sNameForBuilding(stor);

    eEmployingBuildingInfoWidget::initialize(title, stor);

    eResourceType get;
    eResourceType empty;
    eResourceType accept;
    stor->getOrders(get, empty, accept);
    const auto all = stor->canAccept();
    const auto& maxCount = stor->maxCount();

    const auto stWid = centralWidget();

    const auto types = eResourceTypeHelpers::extractResourceTypes(all);

    const auto r = new eResourceStorageStack(window());
    const auto changed = [this, stor]() {
        std::map<eResourceType, int> maxCount;
        eResourceType get;
        eResourceType empty;
        eResourceType accept;
        eResourceType dontaccept;
        this->get(get, empty, accept, dontaccept, maxCount);
        stor->setOrders(get, empty, accept);
        stor->setMaxCount(maxCount);
    };
    r->initialize(stor, types, get, empty, accept,
                  mButtons, mSpinBoxes, maxCount, changed);
    stWid->addWidget(r);
    r->align(eAlignment::center);
    if(stor->type() == eBuildingType::granary) {
        auto* freshness = new eGranaryFreshness(window(), stor);
        stWid->addWidget(freshness);
        freshness->align(eAlignment::center);
        freshness->hide();
        const int row = int(32*resolution().multiplier());
        freshness->setY(row + int(8*resolution().multiplier()));
        const int half = stWid->width()/2;
        const auto tab = [this, stWid, row, half](const std::string& text, int x) {
            auto* button = new eFramedButton(text, window());
            button->setSmallFontSize();
            button->setUnderline(false);
            button->setRenderBg(true);
            button->resize(half, row);
            button->move(x, 0);
            stWid->addWidget(button);
            return button;
        };
        auto* orders = tab("Storage orders", 0);
        auto* fresh = tab("Freshness", half);
        orders->setYellowFontColor();
        orders->setPressAction([r, freshness, orders, fresh]() {
            r->show(); freshness->hide();
            orders->setYellowFontColor(); fresh->setLightFontColor();
        });
        fresh->setPressAction([r, freshness, orders, fresh]() {
            r->hide(); freshness->show();
            fresh->setYellowFontColor(); orders->setLightFontColor();
        });
    }
}

void eStorageInfoWidget::get(eResourceType& get,
                             eResourceType& empty,
                             eResourceType& accept,
                             eResourceType& dontaccept,
                             std::map<eResourceType, int>& count) const {
    get = eResourceType::none;
    empty = eResourceType::none;
    accept = eResourceType::none;
    dontaccept = eResourceType::none;
    for(const auto b : mButtons) {
        const auto type = b.first;
        const int val = b.second->currentValue();
        if(val == 0) {
            dontaccept = dontaccept | type;
        } else if(val == 1) {
            accept = accept | type;
        } else if(val == 2) {
            get = get | type;
        } else if(val == 3) {
            empty = empty | type;
        }
    }
    for(const auto s : mSpinBoxes) {
        const auto type = s.first;
        const int val = s.second->value();
        count[type] = val;
    }
}
