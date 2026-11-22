#include "TrailColor.hpp"

#include "base/BaseSettingNode.hpp"
#include "base/EnableSettingSubNode.hpp"
#include "popups/CuteColorPickPopup.hpp"

Result<std::shared_ptr<SettingV3>> TrailColorSetting::parse(
    const std::string& key,
    const std::string& modID,
    const matjson::Value& json
) {
    auto res = std::make_shared<TrailColorSetting>();
    auto root = checkJson(json, "TrailColorSetting");

    res->parseBaseProperties(key, modID, root);
    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

SettingNodeV3* TrailColorSetting::createNode(float width) {
    auto ret = BaseSettingNode<
        "separate-trail-color",
        TrailColorSetting,
        TrailColorConfig
    >::create(
        std::static_pointer_cast<TrailColorSetting>(shared_from_this()),
        width,
        [](Gamemode gamemode) {
            const auto& setting = getSettingFast<"trail-color", TrailColor>();
            return !setting.p1Config.contains(gamemode)
                && !setting.p2Config.contains(gamemode);
        }
    );

    ret->setResetGamemodeCallback([ret](Gamemode gamemode) {
        auto setting = getSettingFast<"trail-color", TrailColor>();
        setting.p1Config.erase(gamemode);
        setting.p2Config.erase(gamemode);
        
        ret->setValue(setting, nullptr);
    });

    std::array<std::vector<BaseSettingSubNode<TrailColorConfig>*>, 2> nodes;

    for (int i = 0; i < 2; i++) {
        nodes[i] = {
            TrailColorSettingSubNode::create(width),
            EnableSettingSubNode<"trail-color", TrailColor, TrailColorConfig>::create(width, "Trail Color")
        };
    }

    ret->setNodes(std::move(nodes[0]), std::move(nodes[1]));

    return ret;
}

TrailColorSettingSubNode* TrailColorSettingSubNode::create(float width) {
    auto ret = new TrailColorSettingSubNode("Trail Color");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool TrailColorSettingSubNode::init(float width) {
    auto container = CCNode::create();

    m_colorButton = Button::createWithSpriteFrameName("GJ_colorBtn_001.png", [this](Button*) {
        CuteColorPickPopup::create(m_colorButton->getColor(), [this](const ccColor3B& color) {
            m_config.color = color;
            m_callback(m_config);
        })->show();
    });
    m_colorButton->setScale(0.65f);

    container->addChild(m_colorButton);
    container->addChild(AxisGap::create(-1.725f));

    BaseSettingSubNode::init(width, container);

    return true;
}

void TrailColorSettingSubNode::setValue(const TrailColorConfig& config) {
    BaseSettingSubNode<TrailColorConfig>::setValue(config);

    m_colorButton->setColor(config.color);

    m_resetSettingButton->setVisible(config.color != TrailColorConfig().color);

    auto gamemode = m_gamemodeCallback();
    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"trail-color", TrailColor>().get(false, gamemode, true) : getSettingFast<"trail-color", TrailColor>().get(true, gamemode, true);

    m_nameLabel->setColor(current.color != config.color ? ccc3(17, 221, 0) : ccc3(255, 255, 255));

    this->setEnabled(current.enabled);
    
    m_updateCallback();
}

void TrailColorSettingSubNode::onReset() {
    m_config.color = TrailColorConfig().color;
    m_callback(m_config);
}

void TrailColorSettingSubNode::setEnabled(bool enabled) {
    BaseSettingSubNode<TrailColorConfig>::setEnabled(enabled);
    m_colorButton->setOpacity(enabled ? 255 : 100);
    m_colorButton->setColor(enabled ? m_config.color : ccc3(m_config.color.r * 0.5f, m_config.color.g * 0.5f, m_config.color.b * 0.5f));
    m_colorButton->setEnabled(enabled);
}
