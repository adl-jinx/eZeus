#include "etopbarwidget.h"

#include "engine/egameboard.h"
#include "engine/boardData/epopulationdata.h"
#include "textures/egametextures.h"
#include "ebutton.h"
#include "eframedbutton.h"
#include "edatewidget.h"
#include "egamewidget.h"

#include "emainwindow.h"

void eTopBarWidget::initialize() {
    const auto& intrfc = eGameTextures::interface();
    const auto uiScale = resolution().uiScale();
    const int icoll = static_cast<int>(uiScale);
    const int mult = icoll + 1;
    const auto& coll = intrfc[icoll];
    setPadding(0);

    const auto s0 = new eWidget(window());
    s0->setWidth(mult*20);

    mDrachmasWidget = new eTopWidget(window());
    mDrachmasWidget->initialize(coll.fDrachmasTopMenu, "-");

    const auto s1 = new eWidget(window());
    s1->setWidth(mult*20);

    mCityLabel = new eLabel("-", window());
    mCityLabel->setSmallFontSize();
    mCityLabel->setNoPadding();
    mCityLabel->fitContent();

    const auto s2 = new eWidget(window());
    s2->setWidth(mult*20);

    mPopulationWidget = new eTopWidget(window());
    mPopulationWidget->initialize(coll.fPopulationTopMenu, "-");

    const auto s3 = new eWidget(window());
    s3->setWidth(mult*20);

    mDateLabel = new eButton(window());
    mDateLabel->setPressAction([this]() {
        if(!mBoard) return;
        const auto dw = new eDateWidget(window());
        dw->initialize([this](const eDate& d) {
            mBoard->setDate(d);
            mDateLabel->setText(d.shortString());
        }, false);
        dw->setDate(mBoard->date());
        window()->execDialog(dw);
        dw->align(eAlignment::center);
    });
    const eDate date(30, eMonth::january, -1500);
    mDateLabel->setSmallFontSize();
    mDateLabel->setText(date.shortString());
    mDateLabel->fitContent();
    mDateLabel->setEnabled(false);

    const auto s4 = new eWidget(window());
    s4->setWidth(mult*15);

    addWidget(s0);
    addWidget(mCityLabel);
    addWidget(s1);
    addWidget(mDrachmasWidget);
    addWidget(s2);
    addWidget(mPopulationWidget);
    addWidget(s3);
    addWidget(mDateLabel);
    addWidget(s4);

    setHeight(12*mult);

    mCityLabel->align(eAlignment::vcenter);
    mDrachmasWidget->align(eAlignment::vcenter);
    mPopulationWidget->align(eAlignment::vcenter);
    mDateLabel->align(eAlignment::vcenter);

    layoutHorizontally();

    const double scale = resolution().multiplier();
    const int topHeight = height();
    const int rowHeight = int(32*scale);
    auto* controls = new eFramedWidget(window());
    controls->setType(eFrameType::inner);
    controls->resize(width(), rowHeight);
    controls->move(0, topHeight);
    addWidget(controls);
    const std::array<std::string, 3> labels = {"1 Normal", "2 Fast", "3 Faster"};
    const int buttonWidth = int(96*scale);
    for(int i = 0; i < 3; ++i) {
        auto* button = new eFramedButton(labels[i], window());
        button->setFontSize(int(13*scale));
        button->setUnderline(false);
        button->setRenderBg(true);
        button->resize(buttonWidth, rowHeight-int(6*scale));
        button->move(int(5*scale)+i*(buttonWidth+int(4*scale)), int(3*scale));
        button->setTooltip(labels[i]+". Changes simulation speed. P pauses or resumes.");
        button->setPressAction([this, i]() { if(mGW) mGW->setSpeedPreset(i); });
        controls->addWidget(button);
        mSpeedButtons[i] = button;
    }
    mSpeedIndicator = new eLabel(window());
    mSpeedIndicator->setFontSize(int(12*scale));
    const int x = int(308*scale);
    mSpeedIndicator->move(x, 0);
    mSpeedIndicator->resize(width()-x-int(5*scale), rowHeight);
    controls->addWidget(mSpeedIndicator);
    setHeight(topHeight+rowHeight);
}

void eTopBarWidget::setBoard(eGameBoard* const board) {
    mBoard = board;
}

void eTopBarWidget::setGameWidget(eGameWidget* const gw) {
    mGW = gw;
    updateSpeedControls();
}

void eTopBarWidget::updateSpeedControls() {
    if(!mGW || !mSpeedIndicator) return;
    const int id = mGW->speedPreset();
    const std::array<std::string, 3> names = {"Normal x1", "Fast x2", "Faster x4"};
    mSpeedIndicator->setText((mGW->paused() ? "Paused / " : "")+names[id]);
    mSpeedIndicator->setTooltip(mGW->paused() ? "Press P to resume at this speed." : "Simulation speed relative to Normal.");
    // Keep the paused state readable on the smallest supported viewports.
    mSpeedIndicator->setFontSize(int(12*resolution().multiplier()));
    int tw, th;
    mSpeedIndicator->textureSize(tw, th);
    if(tw > mSpeedIndicator->width())
        mSpeedIndicator->setFontSize(std::max(8, int(12*resolution().multiplier()*mSpeedIndicator->width()/tw)));
    for(int i = 0; i < 3; ++i) {
        if(i == id) mSpeedButtons[i]->setYellowFontColor();
        else mSpeedButtons[i]->setLightFontColor();
    }
}

void eTopBarWidget::paintEvent(ePainter& p) {
    // const bool update = (++mTime % 60) == 0;
    if(mBoard) {
        const auto cid = mGW->viewedCity();
        const auto pid = mBoard->personPlayer();
//        const auto pid = mBoard->cityIdToPlayerId(cid);
        const auto& wb = mBoard->world();
        const auto c = wb.cityWithId(cid);

        const auto label = c ? c->name() : "-";
        mCityLabel->setText(label);
        mCityLabel->fitContent();

        const auto popData = mBoard->populationData(cid);
        if(popData) {
            const int pop = popData->population();
            mPopulationWidget->setText(std::to_string(pop));
        } else {
            mPopulationWidget->setText("-");
        }

        const int d = mBoard->drachmas(pid);
        mDrachmasWidget->setText(std::to_string(d));

        mDateLabel->setText(mBoard->date().shortString());
        mDateLabel->setEnabled(mBoard->editorMode());

        int iRes;
        int mult;
        iResAndMult(iRes, mult);
        const auto& intrfc = eGameTextures::interface()[iRes];
        const auto& tex = intrfc.fGameTopBar;
        const int texWidth = tex->width();
        const auto& rend = p.renderer();
        bool flip = false;
        for(int x = width() - texWidth; x > -texWidth; x -= texWidth) {
            tex->render(rend, x, 0, flip);
            flip = !flip;
        }
    } else {
        mDateLabel->setEnabled(false);
    }
}
