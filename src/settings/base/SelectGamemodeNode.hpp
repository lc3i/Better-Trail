#pragma once

#include "Includes.hpp"
#include "BaseSettingSubNode.hpp"

class SelectGamemodeNode : public BaseSettingSubNode<bool> {

private:

    std::vector<CCMenuItemToggler*> m_toggles;
    Gamemode m_gamemode = Gamemode::Any;
    Function<void()> m_callback;
    Function<bool(Gamemode)> m_isDefault;
    Function<void(Gamemode)> m_onResetGamemode;

    SelectGamemodeNode(Function<void()> callback, Function<bool(Gamemode)> isDefault)
        : BaseSettingSubNode<bool>("Gamemode"), m_callback(std::move(callback)), m_isDefault(std::move(isDefault)) {}

    bool init(float width) {
        auto container = CCMenu::create();

        container->setContentSize({0.f ,0.f});
        container->ignoreAnchorPointForPosition(false);
        container->setAnchorPoint({0, 0});
        container->setPosition({0, 0});

        container->setLayout(
            SimpleAxisLayout::create(Axis::Row)
                ->setGap(2.5f)
                ->setMainAxisAlignment(MainAxisAlignment::End)
                ->setMainAxisScaling(AxisScaling::Grow)
                ->setCrossAxisScaling(AxisScaling::Grow)
        );

        auto toggle = CCMenuItemExt::createToggler(
            CCSprite::create("any_on.png"_spr),
            CCSprite::create("any_off.png"_spr),
            [this](CCMenuItemToggler* self) {
                this->onToggle(self);
            }
        );
        toggle->setScale(0.5);
        toggle->toggle(true);
        toggle->setTag(0);

        container->addChild(toggle);

        m_toggles.push_back(toggle);

        const auto addButton = [container, this](std::string_view name, Gamemode gamemode) {
            auto toggle = CCMenuItemExt::createToggler(
                CCSprite::createWithSpriteFrameName(fmt::format("{}_on_001.png", name).c_str()),
                CCSprite::createWithSpriteFrameName(fmt::format("{}_off_001.png", name).c_str()),
                [this](CCMenuItemToggler* self) {
                    this->onToggle(self);
                }
            );
            toggle->setScale(0.5);
            toggle->setTag(static_cast<int>(gamemode));

            container->addChild(toggle);

            m_toggles.push_back(toggle);
        };
        
        addButton("gj_iconBtn", Gamemode::Cube);
        addButton("gj_shipBtn", Gamemode::Ship);
        addButton("gj_ballBtn", Gamemode::Ball);
        addButton("gj_birdBtn", Gamemode::Ufo);
        addButton("gj_dartBtn", Gamemode::Wave);
        addButton("gj_robotBtn", Gamemode::Robot);
        addButton("gj_spiderBtn", Gamemode::Spider);
        addButton("gj_swingBtn", Gamemode::Swing);
        
        container->updateLayout();

        BaseSettingSubNode<bool>::init(width, container);

        container->setLayout(
            SimpleAxisLayout::create(Axis::Row)
                ->setGap(2.5f)
                ->setMainAxisAlignment(MainAxisAlignment::End)
                ->setMainAxisScaling(AxisScaling::Grow)
                ->setCrossAxisScaling(AxisScaling::Grow)
        );

        container->updateLayout();

        m_resetSettingButton->setVisible(false);
        m_resetSettingButton->setActivateCallback([this](Button*) {
            createQuickPopup(
                "Reset",
                fmt::format(
                    "Are you sure you want to <cr>reset</c> <cl>{} Settings</c> to <cy>default</c>?",
                    gamemodeToString(m_gamemode)
                ),
                "Cancel", "Reset",
                [this](auto, bool btn2) {
                    if (btn2) {
                        m_onResetGamemode(m_gamemode);
                    }
                }
            );
        });

        return true;
    }

    void onToggle(CCMenuItemToggler* sender) {
        if (sender->isToggled()) {
            sender->toggle(false);
        } else {
            m_gamemode = static_cast<Gamemode>(sender->getTag());
            m_callback();
        }

        for (auto toggle : m_toggles) {
            if (toggle != sender) {
                toggle->toggle(false);
            }
        }

        this->updateResetButton();
    }

public:

    static SelectGamemodeNode* create(Function<void()> callback, Function<bool(Gamemode)> isDefault, float width) {
        auto ret = new SelectGamemodeNode(std::move(callback), std::move(isDefault));

        if (ret->init(width)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

    void setValue(const bool& config) override {
        setValue(config);
    }

    Gamemode getGamemode() {
        return m_gamemode;
    }

    void updateResetButton() {
        m_resetSettingButton->setVisible(
            m_gamemode != Gamemode::Any
            && !m_isDefault(m_gamemode)
        );
    }

    void setResetGamemodeCallback(Function<void(Gamemode)> onResetGamemode) {
        m_onResetGamemode = std::move(onResetGamemode);
    }
    
};