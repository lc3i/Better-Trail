
#pragma once

#include "Includes.hpp"
#include "BaseSettingSubNode.hpp"
#include "SelectGamemodeNode.hpp"

#include <Geode/ui/Button.hpp>

template <string::ConstexprString SeparateId, typename Setting, typename Config>
class BaseSettingNode : public SettingValueNodeV3<Setting> {

private:

    CCNode* m_container = nullptr;
    SelectGamemodeNode* m_gamemodeSelector = nullptr;
    std::vector<BaseSettingSubNode<Config>*> m_p1Nodes;
    std::vector<BaseSettingSubNode<Config>*> m_p2Nodes;

    bool init(std::shared_ptr<Setting> setting, float width, Function<bool(Gamemode)> isDefault) {
        if (!SettingValueNodeV3<Setting>::init(setting, width)) {
            return false;
        }

        m_container = CCNode::create();
        m_container->setContentWidth(width);
        m_container->setLayout(
            SimpleAxisLayout::create(Axis::Column)
                ->setMainAxisScaling(AxisScaling::Grow)
                ->setCrossAxisScaling(AxisScaling::None)
        );

        this->addChild(m_container);

        m_gamemodeSelector = SelectGamemodeNode::create(
            [this] {
                this->updateState(nullptr);
            },
            std::move(isDefault),
            width
        );

        m_container->addChild(m_gamemodeSelector);

        return true;
    }

    void updateState(CCNode* invoker) override {
        SettingValueNodeV3<Setting>::updateState(invoker);

        if (m_p1Nodes.empty() || m_p2Nodes.empty()) {
            return;
        }

        const auto& value = this->getValue();

        if (getSettingFast<SeparateId, bool>()) {
            for (auto node : m_p1Nodes) {
                node->setMode(SettingMode::P1);
            }

            for (auto node : m_p2Nodes) {
                node->setVisible(true);
                node->setMode(SettingMode::P2);
            }
        } else {
            for (auto node : m_p1Nodes) {
                node->setMode(SettingMode::Single);
            }

            for (auto node : m_p2Nodes) {
                node->setVisible(false);
            }
        }

        m_container->updateLayout();

        this->getNameMenu()->getChildrenExt().back()->setVisible(false);
        this->setContentHeight(m_container->getContentHeight());

        for (auto node : m_p1Nodes) {
            node->setValue(this->getValue().get(true, m_gamemodeSelector->getGamemode(), true));
        }

        for (auto node : m_p2Nodes) {
            node->setValue(this->getValue().get(false, m_gamemodeSelector->getGamemode(), true));
        }
    }

public:

    static BaseSettingNode* create(std::shared_ptr<Setting> setting, float width, Function<bool(Gamemode)> isDefault) {
        auto ret = new BaseSettingNode<SeparateId, Setting, Config>();

        if (ret->init(setting, width, std::move(isDefault))) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

    void setNodes(std::vector<BaseSettingSubNode<Config>*> p1Nodes, std::vector<BaseSettingSubNode<Config>*> p2Nodes) {
        m_p1Nodes = std::move(p1Nodes);
        m_p2Nodes = std::move(p2Nodes);

        for (auto node : m_p1Nodes) {
            m_container->addChild(node);

            node->setCallbacks(
                [self = Ref(this)](const Config& config) {
                    auto current = self->getValue();
                    current.p1Config[self->m_gamemodeSelector->getGamemode()] = config;
                    self->setValue(current, nullptr);
                },
                [self = Ref(this)] {
                    return self->m_gamemodeSelector->getGamemode();
                },
                [self = Ref(this)] {
                    self->m_gamemodeSelector->updateResetButton();
                }
            );
        }

        for (auto node : m_p2Nodes) {
            m_container->addChild(node);

            node->setCallbacks(
                [self = Ref(this)](const Config& config) {
                    auto current = self->getValue();
                    current.p2Config[self->m_gamemodeSelector->getGamemode()] = config;
                    self->setValue(current, nullptr);
                },
                [self = Ref(this)] {
                    return self->m_gamemodeSelector->getGamemode();
                },
                [self = Ref(this)] {
                    self->m_gamemodeSelector->updateResetButton();
                }
            );
        }

        this->updateState(nullptr);
    }

    void setResetGamemodeCallback(Function<void(Gamemode)> onResetGamemode) {
        m_gamemodeSelector->setResetGamemodeCallback(std::move(onResetGamemode));
    }

};
