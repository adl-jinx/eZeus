#include "emodsettingspanel.h"

#include "eframedbutton.h"
#include "eframedwidget.h"
#include "egamedir.h"
#include "emainwindow.h"
#include "emodsettings.h"
#include "engine/egameboard.h"
#include "enumbers.h"

#include <algorithm>
#include <array>
#include <cctype>

namespace {
std::string title(const std::string& key) {
    if(key == "food_spoilage_enabled_b") return "Food spoilage enabled";
    auto name = key.substr(0, key.size() - 2);
    if(name.find("food_") == 0) name.erase(0, 5);
    std::replace(name.begin(), name.end(), '_', ' ');
    name[0] = std::toupper(name[0]);
    return name;
}

class Panel final : public eFramedWidget {
    struct Row {
        eLabel *name, *range, *standard;
        eFramedButton *value, *reset;
    };
    std::array<Row, 8> rows;
    const eModSettings settings = eModSettings::active();
    eGameBoard* board;
    std::vector<std::string> draft;
    std::vector<int> matches;
    eFramedButton *search, *filter, *prev, *next, *defaults, *apply;
    eLabel *status, *counter;
    std::string query, before;
    int page = 0, editing = -1;
    bool replace = false, changedOnly = false, confirm = false;
    const double scale;

    int unit(int x) const { return int(x * scale); }
    int start() const { return page * int(rows.size()); }
    bool changed(int i) const {
        return draft[i] != eModSetting::format(settings.fields[i].current());
    }
    void place(eLabel* label, int x, int y, int w, int h, int font) {
        addWidget(label);
        label->setFontSize(unit(font));
        label->resize(unit(w), unit(h));
        label->move(unit(x), unit(y));
    }
    eLabel* label(const std::string& text, int x, int y, int w, int h, int font = 16) {
        auto l = new eLabel(window());
        place(l, x, y, w, h, font);
        l->setText(text);
        return l;
    }
    eFramedButton* button(const std::string& text, int x, int y, int w, const eAction& action) {
        auto b = new eFramedButton(window());
        place(b, x, y, w, 32, 16);
        b->setUnderline(false);
        b->setRenderBg(true);
        fit(b, text, 16);
        b->setPressAction(action);
        return b;
    }
    void fit(eLabel* l, const std::string& text, int size) {
        l->setText(text);
        if(text.empty()) return;
        l->setFontSize(unit(size));
        int w, h;
        l->textureSize(w, h);
        if(w > l->width()-unit(10))
            l->setFontSize(std::max(8, unit(size)*(l->width()-unit(10))/w));
    }
    void refresh(const std::string& message = {}) {
        matches.clear();
        int count = 0, invalid = -1;
        for(int i = 0; i < int(draft.size()); ++i) {
            const auto& field = settings.fields[i];
            if(changed(i)) {
                ++count;
                double n;
                if(!field.parse(draft[i], n) && invalid < 0) invalid = i;
            } else if(changedOnly && editing != i) continue;
            auto key = field.key;
            std::replace(key.begin(), key.end(), '_', ' ');
            if(key.find(query) != std::string::npos) matches.push_back(i);
        }
        const int pages = std::max(1, (int(matches.size())+int(rows.size())-1)/int(rows.size()));
        page = std::clamp(page, 0, pages-1);
        prev->setEnabled(page > 0);
        next->setEnabled(page+1 < pages);
        counter->setText(std::to_string(page+1)+" / "+std::to_string(pages));
        fit(filter, changedOnly ? "Show all" : "Edits ("+std::to_string(count)+")", 16);
        fit(defaults, confirm ? "Confirm reset" : "Reset all", 16);
        fit(search, "Search   "+query+(editing < 0 ? "_" : ""), 16);
        apply->setEnabled(count > 0 && invalid < 0);
        fit(apply, count ? "Apply ("+std::to_string(count)+")" : "Apply", 16);
        for(int r = 0; r < int(rows.size()); ++r) {
            const auto& row = rows[r];
            const bool show = start()+r < int(matches.size());
            for(eLabel* l : std::array<eLabel*,5>{row.name,row.range,row.standard,row.value,row.reset})
                l->setVisible(show);
            if(!show) continue;
            const int i = matches[start()+r];
            const auto& f = settings.fields[i];
            fit(row.name, (changed(i) ? "* " : "")+title(f.key), 16);
            row.name->setTooltip(f.key);
            row.value->setTooltip(f.integer ? "Whole number. Right-click to undo." : "Decimal number. Right-click to undo.");
            fit(row.value, draft[i]+(editing == i ? "_" : ""), 16);
            if(editing == i) row.value->setYellowFontColor();
            else row.value->setLightFontColor();
            fit(row.range, eModSetting::format(f.low)+" - "+eModSetting::format(f.high), 15);
            fit(row.standard, eModSetting::format(f.standard), 15);
        }
        std::string hint = "Select a value and type. Some changes need a new unit or building.";
        if(editing >= 0) hint = settings.fields[editing].integer ?
            "Type a whole number. Enter finishes editing. Esc undoes this edit." :
            "Use a decimal point. Enter finishes editing. Esc undoes this edit.";
        const bool food = editing >= 0 ? settings.fields[editing].key.find("food_") == 0 :
            (!matches.empty() && settings.fields[matches[start()]].key.find("food_") == 0);
        if(food) hint = "Spoilage: 1 on, 0 off. Shelf life: 0 unlimited, 1 month = 30 days.";
        if(matches.empty()) hint = changedOnly ? "No matching edits." : "No results. Try a shorter search.";
        if(!message.empty()) hint = message;
        if(invalid >= 0) hint = "Outside allowed range or incomplete: "+title(settings.fields[invalid].key);
        if(confirm) hint = "Reset all settings, including hidden rows? Confirm, then Apply to save.";
        fit(status, hint, 15);
    }
    void finish() {
        editing = -1;
        confirm = false;
    }
    void turn(int by) {
        finish();
        page += by;
        refresh();
    }
    void save() {
        finish();
        if(board) board->waitUntilFinished();
        if(!settings.save(draft)) {
            refresh("Could not save numbers.txt. Check file permissions.");
            return;
        }
        eNumbers::sLoad(settings.path);
        for(size_t i = 0; i < draft.size(); ++i)
            draft[i] = eModSetting::format(settings.fields[i].current());
        refresh("Saved. Existing units and buildings may keep earlier values.");
    }
    bool mouseWheelEvent(const eMouseWheelEvent& e) override {
        turn(e.dy() > 0 ? -1 : 1);
        return true;
    }
    bool keyPressEvent(const eKeyPressEvent& e) override {
        const auto k = e.key();
        confirm = false;
        if(k == SDL_SCANCODE_ESCAPE) {
            if(editing >= 0) draft[editing] = before;
            else { releaseKeyboard(); deleteLater(); return true; }
            finish();
        } else if(k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER) {
            finish();
        } else if(k == SDL_SCANCODE_PAGEUP || k == SDL_SCANCODE_PAGEDOWN) {
            turn(k == SDL_SCANCODE_PAGEUP ? -1 : 1);
            return true;
        } else if(editing < 0) {
            if(k == SDL_SCANCODE_BACKSPACE && !query.empty()) query.pop_back();
            if(query.size() < 48) {
                if(k >= SDL_SCANCODE_A && k <= SDL_SCANCODE_Z) query += char('a'+k-SDL_SCANCODE_A);
                if(k == SDL_SCANCODE_SPACE || k == SDL_SCANCODE_MINUS) query += ' ';
            }
            page = 0;
        } else {
            auto& text = draft[editing];
            char c = 0;
            if(k >= SDL_SCANCODE_1 && k <= SDL_SCANCODE_9) c = '1'+k-SDL_SCANCODE_1;
            if(k >= SDL_SCANCODE_KP_1 && k <= SDL_SCANCODE_KP_9) c = '1'+k-SDL_SCANCODE_KP_1;
            if(k == SDL_SCANCODE_0 || k == SDL_SCANCODE_KP_0) c = '0';
            if((k == SDL_SCANCODE_PERIOD || k == SDL_SCANCODE_COMMA || k == SDL_SCANCODE_KP_PERIOD)
               && settings.fields[editing].decimal && (replace || text.find('.') == std::string::npos)) c = '.';
            if(k == SDL_SCANCODE_BACKSPACE && !text.empty()) {
                text.pop_back();
                replace = false;
            }
            if(c) {
                if(replace) text.clear();
                replace = false;
                if(text.size() < 15) text += c;
            }
        }
        refresh();
        return true;
    }
public:
    Panel(eMainWindow* w, eGameBoard* b) : eFramedWidget(w), board(b),
        scale(std::min({resolution().multiplier(), (w->width()-20)/760., (w->height()-20)/548.})) {
        setType(eFrameType::message);
        resize(unit(760), unit(548));
        for(const auto& f : settings.fields) draft.push_back(eModSetting::format(f.current()));
        label("Mod Settings", 20, 12, 720, 32, 23)->setYellowFontColor();
        const bool global = settings.path == eGameDir::numbersPath();
        auto scope = label(global ? "Global settings   /   Adventures can override these values" :
                                    "Adventure settings   /   Only this adventure", 20, 44, 720, 22, 15);
        scope->setTooltip(settings.path);
        search = button("", 24, 76, 310, [this]{ finish(); refresh(); });
        button("Clear", 340, 76, 68, [this]{ finish(); query.clear(); page = 0; refresh(); });
        filter = button("", 416, 76, 112, [this]{ finish(); changedOnly = !changedOnly; page = 0; refresh(); });
        filter->setTooltip("Toggle between all settings and pending edits");
        prev = button("Prev", 541, 76, 59, [this]{ turn(-1); });
        counter = label("", 601, 76, 74, 32, 14);
        next = button("Next", 676, 76, 60, [this]{ turn(1); });
        label("Parameter", 24, 114, 324, 26)->setTextAlignment(eAlignment::left | eAlignment::vcenter);
        label("Value", 350, 114, 108, 26);
        label("Range", 460, 114, 126, 26);
        label("Default", 584, 114, 86, 26, 14);
        for(int r = 0; r < int(rows.size()); ++r) {
            auto& row = rows[r];
            const int y = 144+38*r;
            row.name = label("", 24, y, 324, 32);
            row.name->setTextAlignment(eAlignment::left | eAlignment::vcenter);
            row.value = button("", 350, y, 108, [this,r]{
                confirm = false;
                editing = matches[start()+r];
                before = draft[editing];
                replace = true;
                refresh();
            });
            row.value->setRightPressAction([this,r]{
                const int i = matches[start()+r];
                finish();
                draft[i] = eModSetting::format(settings.fields[i].current());
                refresh();
            });
            row.range = label("", 460, y, 126, 32);
            row.standard = label("", 588, y, 78, 32);
            row.reset = button("Reset", 668, y, 68, [this,r]{
                const int i = matches[start()+r];
                finish();
                draft[i] = eModSetting::format(settings.fields[i].standard);
                refresh();
            });
        }
        status = label("", 20, 450, 720, 32);
        defaults = button("", 24, 490, 150, [this]{
            editing = -1;
            if(confirm) for(size_t i = 0; i < draft.size(); ++i)
                draft[i] = eModSetting::format(settings.fields[i].standard);
            confirm = !confirm;
            refresh();
        });
        button("Undo all", 182, 490, 116, [this]{
            finish();
            for(size_t i = 0; i < draft.size(); ++i) draft[i] = eModSetting::format(settings.fields[i].current());
            refresh();
        });
        button("Food spoilage", 306, 490, 164, [this]{
            finish();
            changedOnly = false;
            query = "food ";
            page = 0;
            refresh();
        })->setTooltip("Show all shelf lives. Clear returns to all settings.");
        button("Close", 478, 490, 118, [this]{ releaseKeyboard(); deleteLater(); })
            ->setTooltip("Discard unapplied edits and close");
        apply = button("", 604, 490, 132, [this]{ save(); });
        refresh();
        grabKeyboard();
    }
};
}

void showModSettings(eMainWindow* window, eGameBoard* board) {
    if(!board) eNumbers::sLoad();
    auto panel = new Panel(window, board);
    window->execDialog(panel, false);
    panel->align(eAlignment::center);
}
