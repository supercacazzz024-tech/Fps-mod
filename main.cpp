#include <Geode/Geode.hpp>
#include <Geode/modify/MenuLayer.hpp>
#include <Geode/ui/Popup.hpp>

using namespace geode::prelude;

static void applyFPS() {
    auto fps = Mod::get()->getSettingValue<int64_t>("fps");
    CCDirector::get()->setAnimationInterval(1.0 / static_cast<double>(fps));
}

static int const OPTIONS[6] = {30, 35, 40, 45, 50, 60};

class FPSPopup : public Popup {
protected:
    bool init() {
        if (!Popup::init(280.f, 160.f)) return false;
        this->setTitle("Elige tus FPS");
        for (int i = 0; i < 6; i++) {
            auto spr = ButtonSprite::create(fmt::format("{}", OPTIONS[i]).c_str(),
                50, true, "bigFont.fnt", "GJ_button_01.png", 30.f, .7f);
            auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(FPSPopup::onPick));
            btn->setTag(OPTIONS[i]);
            btn->setPosition({60.f + (i % 3) * 80.f, i < 3 ? 90.f : 45.f});
            m_buttonMenu->addChild(btn);
        }
        return true;
    }

    void onPick(CCObject* sender) {
        int fps = sender->getTag();
        Mod::get()->setSettingValue<int64_t>("fps", fps);
        applyFPS();
        Notification::create(fmt::format("Limite: {} FPS", fps), NotificationIcon::Success)->show();
        this->onClose(nullptr);
    }

public:
    static FPSPopup* create() {
        auto ret = new FPSPopup();
        if (ret->init()) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

class $modify(FPSMenuLayer, MenuLayer) {
    bool init() {
        if (!MenuLayer::init()) return false;
        applyFPS();

        auto spr = CCSprite::create("fps-button.png"_spr);
        auto btn = CCMenuItemSpriteExtra::create(spr, this, menu_selector(FPSMenuLayer::onFPS));
        auto menu = CCMenu::create();
        menu->setID("fps-menu"_spr);
        menu->addChild(btn);
        auto size = CCDirector::get()->getWinSize();
        menu->setPosition({size.width / 2, size.height / 2 - 60.f});
        this->addChild(menu, 10);
        return true;
    }

    void onFPS(CCObject*) {
        FPSPopup::create()->show();
    }
};
#include <Geode/modify/CCDirector.hpp>
#include <chrono>
#include <thread>

class $modify(CCDirector) {
    void drawScene() {
        using clock = std::chrono::steady_clock;
        static auto next = clock::now();
        auto fps = Mod::get()->getSettingValue<int64_t>("fps");
        if (fps < 60) {
            next += std::chrono::microseconds(1000000 / fps);
            if (next > clock::now()) std::this_thread::sleep_until(next);
            else next = clock::now();
        }
        CCDirector::drawScene();
    }
};
