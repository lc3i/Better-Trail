#include "TrailSize.hpp"

#include "base/BaseSettingNode.hpp"
#include "base/EnableSettingSubNode.hpp"

Result<std::shared_ptr<SettingV3>> TrailSizeSetting::parse(
    const std::string& key,
    const std::string& modID,
    const matjson::Value& json
) {
    auto res = std::make_shared<TrailSizeSetting>();
    auto root = checkJson(json, "TrailSizeSetting");

    res->parseBaseProperties(key, modID, root);
    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

SettingNodeV3* TrailSizeSetting::createNode(float width) {
    auto ret = BaseSettingNode<
        "separate-trail-size",
        TrailSizeSetting,
        TrailSizeConfig
    >::create(
        std::static_pointer_cast<TrailSizeSetting>(shared_from_this()),
        width,
        [](Gamemode gamemode) {
            const auto& setting = getSettingFast<"trail-size", TrailSize>();
            return !setting.p1Config.contains(gamemode)
                && !setting.p2Config.contains(gamemode);
        }
    );

    ret->setResetGamemodeCallback([ret](Gamemode gamemode) {
        auto setting = getSettingFast<"trail-size", TrailSize>();
        setting.p1Config.erase(gamemode);
        setting.p2Config.erase(gamemode);
        
        ret->setValue(setting, nullptr);
    });

    std::array<std::vector<BaseSettingSubNode<TrailSizeConfig>*>, 2> nodes;

    for (int i = 0; i < 2; i++) {
        nodes[i] = {
            TrailSizeSettingNode::create(width),
            EnableSettingSubNode<"trail-size", TrailSize, TrailSizeConfig>::create(width, "Trail Size")
        };
    }

    ret->setNodes(std::move(nodes[0]), std::move(nodes[1]));

    return ret;
}

TrailSizeSettingNode* TrailSizeSettingNode::create(float width) {
    auto ret = new TrailSizeSettingNode("Trail Size");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool TrailSizeSettingNode::init(float width) {
    auto container = CCNode::create();

    m_input = TextInput::create(60, "10.0");
    m_input->setScale(0.48f);

    container->addChild(m_input);

    container->addChild(AxisGap::create(2.5f));

    m_label = CCLabelBMFont::create("x", "bigFont.fnt");
    m_label->setOpacity(185);
    m_label->setScale(0.31f);

    container->addChild(m_label);

    container->addChild(AxisGap::create(11.f));

    m_slider = SliderNode::create([this](SliderNode* sender, float value) {
        if (m_ignoreCallback) {
            return;
        }

        m_ignoreCallback = true;

        m_config.size = value;
        m_callback(m_config);

        m_ignoreCallback = false;
    });
    m_slider->setMin(1.f);
    m_slider->setMax(75.f);
    m_slider->linkTextInput(m_input, 2);
    m_slider->setScale(0.45f);

    container->addChild(m_slider);

    BaseSettingSubNode::init(width, container);

    return true;
}

void TrailSizeSettingNode::setValue(const TrailSizeConfig& config) {
    BaseSettingSubNode<TrailSizeConfig>::setValue(config);

    if (!m_ignoreCallback) {
        m_ignoreCallback = true;

        m_slider->setValue(config.size);

        m_ignoreCallback = false;
    }

    m_resetSettingButton->setVisible(config.size != TrailSizeConfig().size);

    auto gamemode = m_gamemodeCallback();
    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"trail-size", TrailSize>().get(false, gamemode, true) : getSettingFast<"trail-size", TrailSize>().get(true, gamemode, true);

    m_nameLabel->setColor(current.size != config.size ? ccc3(17, 221, 0) : ccc3(255, 255, 255));

    this->setEnabled(current.enabled);

    m_updateCallback();
}

void TrailSizeSettingNode::onReset() {
    m_config.size = TrailSizeConfig().size;
    m_callback(m_config);
}

void TrailSizeSettingNode::setEnabled(bool enabled) {
    BaseSettingSubNode<TrailSizeConfig>::setEnabled(enabled);
    m_label->setOpacity(enabled ? 185 : 80);
    m_input->setEnabled(enabled);
    m_input->getBGSprite()->setOpacity(enabled ? 90 : 45);
    m_input->getContentLabel()->setOpacity(enabled ? 255 : 110);
    m_input->getPlaceholderLabel()->setOpacity(enabled ? 255 : 110);
    m_slider->setReadOnly(!enabled);
    m_slider->setOpacity(enabled ? 255 : 90);
}
