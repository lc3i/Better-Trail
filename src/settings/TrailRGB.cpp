#include "TrailRGB.hpp"

#include "base/BaseSettingNode.hpp"
#include "base/EnableSettingSubNode.hpp"

Result<std::shared_ptr<SettingV3>> TrailRGBSetting::parse(
    const std::string& key,
    const std::string& modID,
    const matjson::Value& json
) {
    auto res = std::make_shared<TrailRGBSetting>();
    auto root = checkJson(json, "TrailRGBSetting");

    res->parseBaseProperties(key, modID, root);
    root.checkUnknownKeys();

    return root.ok(std::static_pointer_cast<SettingV3>(res));
}

SettingNodeV3* TrailRGBSetting::createNode(float width) {
    auto ret = BaseSettingNode<
        "separate-trail-rgb",
        TrailRGBSetting,
        TrailRGBConfig
    >::create(
        std::static_pointer_cast<TrailRGBSetting>(shared_from_this()),
        width,
        [](Gamemode gamemode) {
            const auto& setting = getSettingFast<"trail-rgb", TrailRGB>();
            return !setting.p1Config.contains(gamemode)
                && !setting.p2Config.contains(gamemode);
        }
    );

    ret->setResetGamemodeCallback([ret](Gamemode gamemode) {
        auto setting = getSettingFast<"trail-rgb", TrailRGB>();
        setting.p1Config.erase(gamemode);
        setting.p2Config.erase(gamemode);
        
        ret->setValue(setting, nullptr);
    });

    std::array<std::vector<BaseSettingSubNode<TrailRGBConfig>*>, 2> nodes;

    for (int i = 0; i < 2; i++) {
        nodes[i] = {
            TrailRGBPreviewSettingNode::create(width),
            TrailRGBSpeedSettingNode::create(width),
            TrailRGBSaturationSettingNode::create(width),
            EnableSettingSubNode<"trail-rgb", TrailRGB, TrailRGBConfig>::create(width, "Trail RGB")
        };
    }

    ret->setNodes(std::move(nodes[0]), std::move(nodes[1]));

    return ret;
}

TrailRGBPreviewSettingNode* TrailRGBPreviewSettingNode::create(float width) {
    auto ret = new TrailRGBPreviewSettingNode("RGB Preview");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool TrailRGBPreviewSettingNode::init(float width) {
    auto container = CCNode::create();

    m_sprite = CCSprite::createWithSpriteFrameName("GJ_colorBtn_001.png");
    m_sprite->setScale(0.65f);

    container->addChild(m_sprite);
    container->addChild(AxisGap::create(-1.725f));

    BaseSettingSubNode::init(width, container);

    return true;
}

void TrailRGBPreviewSettingNode::updateRGB(float dt) {
    auto duration = 5.f / m_config.speed;

    m_rgbTime += dt;

    if (m_rgbTime > duration) {
        m_rgbTime = m_rgbTime - duration;
    }

    auto t = m_rgbTime / duration;

    auto r = clampf(std::abs(6.f * t - 3.f) - 1.f, 0.f, 1.f);
    auto g = clampf(2.f - std::abs(6.f * t - 2.f), 0.f, 1.f);
    auto b = clampf(2.f - std::abs(6.f * t - 4.f), 0.f, 1.f);
    auto pastel = 1.f - m_config.saturation;

    r = r + (1.f - r) * pastel;
    g = g + (1.f - g) * pastel;
    b = b + (1.f - b) * pastel;

    auto color = ccc3(
        r * 255 * (this->isEnabled() ? 1.f : 0.5f),
        g * 255 * (this->isEnabled() ? 1.f : 0.5f),
        b * 255 * (this->isEnabled() ? 1.f : 0.5f)
    );

    m_sprite->setColor(color);
}

void TrailRGBPreviewSettingNode::setValue(const TrailRGBConfig& config) {
    BaseSettingSubNode<TrailRGBConfig>::setValue(config);

    m_resetSettingButton->setVisible(false);

    this->schedule(schedule_selector(TrailRGBPreviewSettingNode::updateRGB));

    auto gamemode = m_gamemodeCallback();
    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"trail-rgb", TrailRGB>().get(false, gamemode, true) : getSettingFast<"trail-rgb", TrailRGB>().get(true, gamemode, true);

    this->setEnabled(current.enabled);
}

void TrailRGBPreviewSettingNode::setEnabled(bool enabled) {
    BaseSettingSubNode<TrailRGBConfig>::setEnabled(enabled);
    m_sprite->setOpacity(enabled ? 255 : 100);
}

TrailRGBSpeedSettingNode* TrailRGBSpeedSettingNode::create(float width) {
    auto ret = new TrailRGBSpeedSettingNode("RGB Speed");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool TrailRGBSpeedSettingNode::init(float width) {
    auto container = CCNode::create();

    m_input = TextInput::create(60, "1.0");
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

        m_config.speed = value;
        m_callback(m_config);

        m_ignoreCallback = false;
    });
    m_slider->setMin(0.05f);
    m_slider->setMax(5.f);
    m_slider->linkTextInput(m_input, 2);
    m_slider->setScale(0.45f);

    container->addChild(m_slider);

    BaseSettingSubNode::init(width, container);

    return true;
}

void TrailRGBSpeedSettingNode::setValue(const TrailRGBConfig& config) {
    BaseSettingSubNode<TrailRGBConfig>::setValue(config);

    if (!m_ignoreCallback) {
        m_ignoreCallback = true;

        m_slider->setValue(config.speed);

        m_ignoreCallback = false;
    }

    m_resetSettingButton->setVisible(config.speed != TrailRGBConfig().speed);
    auto gamemode = m_gamemodeCallback();

    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"trail-rgb", TrailRGB>().get(false, gamemode, true) : getSettingFast<"trail-rgb", TrailRGB>().get(true, gamemode, true);

    m_nameLabel->setColor(current.speed != config.speed ? ccc3(17, 221, 0) : ccc3(255, 255, 255));

    this->setEnabled(current.enabled);

    m_updateCallback();
}

void TrailRGBSpeedSettingNode::onReset() {
    m_config.speed = TrailRGBConfig().speed;
    m_callback(m_config);
}

void TrailRGBSpeedSettingNode::setEnabled(bool enabled) {
    BaseSettingSubNode<TrailRGBConfig>::setEnabled(enabled);
    m_label->setOpacity(enabled ? 185 : 80);
    m_input->setEnabled(enabled);
    m_input->getBGSprite()->setOpacity(enabled ? 90 : 45);
    m_input->getContentLabel()->setOpacity(enabled ? 255 : 110);
    m_input->getPlaceholderLabel()->setOpacity(enabled ? 255 : 110);
    m_slider->setReadOnly(!enabled);
    m_slider->setOpacity(enabled ? 255 : 90);
}

TrailRGBSaturationSettingNode* TrailRGBSaturationSettingNode::create(float width) {
    auto ret = new TrailRGBSaturationSettingNode("RGB Saturation");

    if (ret->init(width)) {
        ret->autorelease();
        return ret;
    }

    delete ret;
    return nullptr;
}

bool TrailRGBSaturationSettingNode::init(float width) {
    auto container = CCNode::create();

    m_input = TextInput::create(60, "1.0");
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

        m_config.saturation = value;
        m_callback(m_config);

        m_ignoreCallback = false;
    });
    m_slider->setMin(0.f);
    m_slider->setMax(1.f);
    m_slider->linkTextInput(m_input, 2);
    m_slider->setScale(0.45f);

    container->addChild(m_slider);

    BaseSettingSubNode::init(width, container);

    return true;
}

void TrailRGBSaturationSettingNode::setValue(const TrailRGBConfig& config) {
    BaseSettingSubNode<TrailRGBConfig>::setValue(config);

    if (!m_ignoreCallback) {
        m_ignoreCallback = true;

        m_slider->setValue(config.saturation);

        m_ignoreCallback = false;
    }

    m_resetSettingButton->setVisible(config.saturation != TrailRGBConfig().saturation);
    
    auto gamemode = m_gamemodeCallback();
    auto current = this->getMode() == SettingMode::P2 ? getSettingFast<"trail-rgb", TrailRGB>().get(false, gamemode, true) : getSettingFast<"trail-rgb", TrailRGB>().get(true, gamemode, true);

    m_nameLabel->setColor(current.saturation != config.saturation ? ccc3(17, 221, 0) : ccc3(255, 255, 255));

    this->setEnabled(current.enabled);
    
    m_updateCallback();
}

void TrailRGBSaturationSettingNode::onReset() {
    m_config.saturation = TrailRGBConfig().saturation;
    m_callback(m_config);
}

void TrailRGBSaturationSettingNode::setEnabled(bool enabled) {
    BaseSettingSubNode<TrailRGBConfig>::setEnabled(enabled);
    m_label->setOpacity(enabled ? 185 : 80);
    m_input->setEnabled(enabled);
    m_input->getBGSprite()->setOpacity(enabled ? 90 : 45);
    m_input->getContentLabel()->setOpacity(enabled ? 255 : 110);
    m_input->getPlaceholderLabel()->setOpacity(enabled ? 255 : 110);
    m_slider->setReadOnly(!enabled);
    m_slider->setOpacity(enabled ? 255 : 90);
}
