#include "PointThreshold.hpp"

#include "base/BaseSettingNode.hpp"

Result<std::shared_ptr<SettingV3>> PointThresholdSetting::parse(
    const std::string& key,
    const std::string& modID,
    const matjson::Value& json
) {
    auto res = std::make_shared<PointThresholdSetting>();
    auto root = checkJson(json, "PointThresholdSetting");

    res->parseBaseProperties(key, modID, root);
    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

SettingNodeV3* PointThresholdSetting::createNode(float width) {
    auto ret = BaseSettingNode<
        "separate-point-threshold",
        PointThresholdSetting,
        PointThresholdConfig
    >::create(
        std::static_pointer_cast<PointThresholdSetting>(shared_from_this()),
        width,
        [](Gamemode gamemode) {
            const auto& setting = getSettingFast<"point-threshold", PointThreshold>();
            return !setting.p1Config.contains(gamemode)
                && !setting.p2Config.contains(gamemode);
        }
    );

    ret->setResetGamemodeCallback([ret](Gamemode gamemode) {
        auto setting = getSettingFast<"point-threshold", PointThreshold>();
        setting.p1Config.erase(gamemode);
        setting.p2Config.erase(gamemode);
        
        ret->setValue(setting, nullptr);
    });

    std::array<std::vector<BaseSettingSubNode<PointThresholdConfig>*>, 2> nodes;

    for (int i = 0; i < 2; i++) {
        nodes[i] = {
            PointThresholdSettingNode::create(width)
        };
    }

    ret->setNodes(std::move(nodes[0]), std::move(nodes[1]));

    return ret;
}

PointThresholdSettingNode* PointThresholdSettingNode::create(float width) {
    auto ret = new PointThresholdSettingNode("Point Threshold");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool PointThresholdSettingNode::init(float width) {
    auto container = CCNode::create();

    m_input = TextInput::create(60, "1.0");
    m_input->setScale(0.48f);

    container->addChild(m_input);

    container->addChild(AxisGap::create(11.f));

    m_slider = SliderNode::create([this](SliderNode* sender, float value) {
        if (m_ignoreCallback) {
            return;
        }

        m_ignoreCallback = true;

        m_config.threshold = value;
        m_callback(m_config);

        m_ignoreCallback = false;
    });
    m_slider->setMin(0.f);
    m_slider->setMax(10.f);
    m_slider->linkTextInput(m_input, 2);
    m_slider->setScale(0.45f);

    container->addChild(m_slider);

    BaseSettingSubNode::init(width, container);

    return true;
}

void PointThresholdSettingNode::setValue(const PointThresholdConfig& config) {
    BaseSettingSubNode<PointThresholdConfig>::setValue(config);

    if (!m_ignoreCallback) {
        m_ignoreCallback = true;

        m_slider->setValue(config.threshold);

        m_ignoreCallback = false;
    }

    m_resetSettingButton->setVisible(config.threshold != PointThresholdConfig().threshold);

    auto gamemode = m_gamemodeCallback();
    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"point-threshold", PointThreshold>().get(false, gamemode, true) : getSettingFast<"point-threshold", PointThreshold>().get(true, gamemode, true);

    m_nameLabel->setColor(current.threshold != config.threshold ? ccc3(17, 221, 0) : ccc3(255, 255, 255));
    
    m_updateCallback();
}

void PointThresholdSettingNode::onReset() {
    m_config.threshold = PointThresholdConfig().threshold;
    m_callback(m_config);
}
