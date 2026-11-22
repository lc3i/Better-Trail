#pragma once

#include "Includes.hpp"
#include "BaseSettingNode.hpp"
#include "BaseSettingSubNode.hpp"

#include <Geode/loader/SettingV3.hpp>
#include <Geode/loader/Mod.hpp>
#include <Geode/ui/Button.hpp>

template <typename Tag, string::ConstexprString SeparateId, bool Default = false>
struct BoolToggleValue {
    std::unordered_map<Gamemode, bool> p1Config = { { Gamemode::Any, Default }};
    std::unordered_map<Gamemode, bool> p2Config = { { Gamemode::Any, Default }};

    bool defaultValue = Default;

    bool operator==(const BoolToggleValue&) const = default;

    explicit operator bool() const {
        for (const auto& [_, config] : p1Config) {
            if (config) {
                return true;
            }
        }

        for (const auto& [_, config] : p2Config) {
            if (config) {
                return true;
            }
        }

        return false;
    }

    const bool& getFor(const std::unordered_map<Gamemode, bool>& config, Gamemode gamemode) const {
        if (config.contains(gamemode)) {
            return config.at(gamemode);
        }

        if (config.contains(Gamemode::Any)) {
            return config.at(Gamemode::Any);
        } else {
            return defaultValue;
        }
    }
    
    const bool& get(bool player1, Gamemode gamemode, bool absolute = false) const {
        if (absolute) {
            if (player1) {
                return this->getFor(p1Config, gamemode);
            } else {
                return this->getFor(p2Config, gamemode);
            }
        }
        
        if (player1 || !getSettingFast<SeparateId, bool>()) {
            return this->getFor(p1Config, gamemode);
        }
        
        return this->getFor(p2Config, gamemode);
    }
};

template <typename Tag, string::ConstexprString SeparateId, bool Default>
struct matjson::Serialize<BoolToggleValue<Tag, SeparateId, Default>> {

    static matjson::Value toJson(const BoolToggleValue<Tag, SeparateId, Default>& value) {
        auto obj = matjson::Value{};

        obj["p1"] = value.getFor(value.p1Config, Gamemode::Any);
        obj["p2"] = value.getFor(value.p2Config, Gamemode::Any);

        for (int i = 1; i < 9; i++) {
            auto gamemode = static_cast<Gamemode>(i);

            if (value.p1Config.contains(gamemode)) {
                obj[fmt::format("p1-{}", i)] = value.p1Config.at(gamemode);
            }

            if (value.p2Config.contains(gamemode)) {
                obj[fmt::format("p2-{}", i)] = value.p2Config.at(gamemode);
            }
        }

        return obj;
    }

    static Result<BoolToggleValue<Tag, SeparateId, Default>> fromJson(const matjson::Value& value) {
        auto ret = BoolToggleValue<Tag, SeparateId, Default>{
            { { Gamemode::Any, value["p1"].asBool().unwrapOr(Default) } },
            { { Gamemode::Any, value["p2"].asBool().unwrapOr(Default) } }
        };

        for (int i = 1; i < 9; i++) {
            auto gamemode = static_cast<Gamemode>(i);

            if (value.contains(fmt::format("p1-{}", i))) {
                ret.p1Config[gamemode] = value[fmt::format("p1-{}", i)].asBool().unwrapOr(Default);
            }

            if (value.contains(fmt::format("p2-{}", i))) {
                ret.p2Config[gamemode] = value[fmt::format("p2-{}", i)].asBool().unwrapOr(Default);
            }
        }

        return Ok(ret);
    }

};

template <string::ConstexprString SettingId, string::ConstexprString Name, typename Value>
class BoolToggleSubNode : public BaseSettingSubNode<bool> {

private:

    CCMenuItemToggler* m_toggle = nullptr;

    BoolToggleSubNode()
        : BaseSettingSubNode(std::string(Name.data())) {}

    bool init(float width) {
        auto container = CCMenu::create();
        container->setContentSize({0, 0});

        m_toggle = CCMenuItemExt::createTogglerWithStandardSprites(0.55f, [this](CCMenuItemToggler*) {
            queueInMainThread([self = Ref(this)] {
                self->m_config = self->m_toggle->isToggled();
                self->m_callback(self->m_config);
            });
        });
        m_toggle->setCascadeOpacityEnabled(true);

        container->addChild(m_toggle);
        container->addChild(AxisGap::create(1.725f));

        BaseSettingSubNode::init(width, container);

        return true;
    }

    void setValue(const bool& config) override {
        BaseSettingSubNode<bool>::setValue(config);

        m_toggle->toggle(config);

        this->m_resetSettingButton->setVisible(config != Value().p1Config.at(Gamemode::Any));

        auto gamemode = m_gamemodeCallback();
        auto current = this->getMode() == SettingMode::P2 ? getSettingFast<SettingId, Value>().get(false, gamemode, true) : getSettingFast<SettingId, Value>().get(true, gamemode, true);

        this->m_nameLabel->setColor(current != config ? ccc3(17, 221, 0) : ccc3(255, 255, 255));

        m_updateCallback();
    }

    void onReset() override {
        this->m_config = Value().p1Config.at(Gamemode::Any);
        this->m_callback(this->m_config);
    }

public:

    static BoolToggleSubNode* create(float width) {
        auto ret = new BoolToggleSubNode();

        if (ret->init(width)) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

};

template <string::ConstexprString SettingId, string::ConstexprString SeparateId, string::ConstexprString Name, typename Value>
class BoolToggleSetting : public SettingBaseValueV3<Value> {

private:

public:

    static Result<std::shared_ptr<SettingV3>> parse(const std::string& key, const std::string& modID, const matjson::Value& json) {
        auto res = std::make_shared<BoolToggleSetting>();
        auto root = checkJson(json, "BoolToggleSetting");

        res->parseBaseProperties(key, modID, root);
        root.checkUnknownKeys();

        return root.ok(std::static_pointer_cast<SettingV3>(res));
    }

    SettingNodeV3* createNode(float width) override {
        auto ret = BaseSettingNode<
            SeparateId,
            BoolToggleSetting,
            bool
        >::create(
            std::static_pointer_cast<BoolToggleSetting>(this->shared_from_this()),
            width,
            [](Gamemode gamemode) {
                const auto& setting = getSettingFast<SettingId, Value>();
                return !setting.p1Config.contains(gamemode)
                    && !setting.p2Config.contains(gamemode);
            }
        );

        ret->setResetGamemodeCallback([ret](Gamemode gamemode) {
            auto setting = getSettingFast<SettingId, Value>();
            setting.p1Config.erase(gamemode);
            setting.p2Config.erase(gamemode);
            
            ret->setValue(setting, nullptr);
        });

        std::array<std::vector<BaseSettingSubNode<bool>*>, 2> nodes;

        for (int i = 0; i < 2; i++) {
            nodes[i] = {
                BoolToggleSubNode<SettingId, Name, Value>::create(width)
            };
        }

        ret->setNodes(std::move(nodes[0]), std::move(nodes[1]));

        return ret;
    }

};
