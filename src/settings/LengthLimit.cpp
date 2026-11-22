#include "LengthLimit.hpp"

#include "base/BaseSettingNode.hpp"

Result<std::shared_ptr<SettingV3>> LengthLimitSetting::parse(
    const std::string& key,
    const std::string& modID,
    const matjson::Value& json
) {
    auto res = std::make_shared<LengthLimitSetting>();
    auto root = checkJson(json, "LengthLimitSetting");

    res->parseBaseProperties(key, modID, root);
    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

SettingNodeV3* LengthLimitSetting::createNode(float width) {
    auto ret = BaseSettingNode<
        "separate-length-limit",
        LengthLimitSetting,
        LengthLimitConfig
    >::create(
        std::static_pointer_cast<LengthLimitSetting>(shared_from_this()),
        width,
        [](Gamemode gamemode) {
            const auto& setting = getSettingFast<"length-limit", LengthLimit>();
            return !setting.p1Config.contains(gamemode)
                && !setting.p2Config.contains(gamemode);
        }
    );

    ret->setResetGamemodeCallback([ret](Gamemode gamemode) {
        auto setting = getSettingFast<"length-limit", LengthLimit>();
        setting.p1Config.erase(gamemode);
        setting.p2Config.erase(gamemode);
        
        ret->setValue(setting, nullptr);
    });

    std::array<std::vector<BaseSettingSubNode<LengthLimitConfig>*>, 2> nodes;

    for (int i = 0; i < 2; i++) {
        nodes[i] = {
            LengthLimitSettingNode::create(width)
        };
    }

    ret->setNodes(std::move(nodes[0]), std::move(nodes[1]));

    return ret;
}

LengthLimitSettingNode* LengthLimitSettingNode::create(float width) {
    auto ret = new LengthLimitSettingNode("Length Limit");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool LengthLimitSettingNode::init(float width) {
    auto container = CCNode::create();

    m_input = TextInput::create(60, "300");
    m_input->setScale(0.48f);

    container->addChild(m_input);

    container->addChild(AxisGap::create(11.f));

    m_slider = SliderNode::create([this](SliderNode* sender, float value) {
        if (m_ignoreCallback) {
            return;
        }

        m_ignoreCallback = true;

        m_config.limit = value;
        m_callback(m_config);

        m_ignoreCallback = false;
    });
    m_slider->setMin(20.f);
    m_slider->setMax(1000.f);
    m_slider->linkTextInput(m_input, 0);
    m_slider->setScale(0.45f);

    container->addChild(m_slider);

    BaseSettingSubNode::init(width, container);

    return true;
}

void LengthLimitSettingNode::setValue(const LengthLimitConfig& config) {
    BaseSettingSubNode<LengthLimitConfig>::setValue(config);

    if (!m_ignoreCallback) {
        m_ignoreCallback = true;

        m_slider->setValue(config.limit);

        m_ignoreCallback = false;
    }

    m_resetSettingButton->setVisible(config.limit != LengthLimitConfig().limit);

    auto gamemode = m_gamemodeCallback();        
    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"length-limit", LengthLimit>().get(false, gamemode, true) : getSettingFast<"length-limit", LengthLimit>().get(true, gamemode, true);

    m_nameLabel->setColor(current.limit != config.limit ? ccc3(17, 221, 0) : ccc3(255, 255, 255));

    m_updateCallback();
}

void LengthLimitSettingNode::onReset() {
    m_config.limit = LengthLimitConfig().limit;
    m_callback(m_config);
}
