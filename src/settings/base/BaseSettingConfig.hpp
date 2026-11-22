#pragma once

#include "Includes.hpp"

template <typename Config, string::ConstexprString SeparateId>
struct BaseSettingConfig {
    std::unordered_map<Gamemode, Config> p1Config = { { Gamemode::Any, Config{} } };
    std::unordered_map<Gamemode, Config> p2Config = { { Gamemode::Any, Config{} } };

    Config defaultValue = Config{};

    bool operator==(const BaseSettingConfig&) const = default;

    explicit operator bool() const {
        for (const auto& [_, config] : p1Config) {
            if (config.enabled) {
                return true;
            }
        }

        for (const auto& [_, config] : p2Config) {
            if (config.enabled) {
                return true;
            }
        }

        return false;
    }

    const Config& getFor(const std::unordered_map<Gamemode, Config>& config, Gamemode gamemode) const {
        if (config.contains(gamemode)) {
            return config.at(gamemode);
        }

        if (config.contains(Gamemode::Any)) {
            return config.at(Gamemode::Any);
        } else {
            return defaultValue;
        }
    }

    const Config& get(bool player1, Gamemode gamemode, bool absolute = false) const {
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

template <typename Config, string::ConstexprString SeparateId>
struct matjson::Serialize<BaseSettingConfig<Config, SeparateId>> {

    static matjson::Value toJson(const BaseSettingConfig<Config, SeparateId>& value) {
        auto obj = matjson::Value{};

        obj["p1"] = value.get(true, Gamemode::Any);
        obj["p2"] = value.get(false, Gamemode::Any);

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

    static Result<BaseSettingConfig<Config, SeparateId>> fromJson(const matjson::Value& value) {
        auto ret = BaseSettingConfig<Config, SeparateId>{
            { { Gamemode::Any, value["p1"].as<Config>().unwrapOr(Config{}) } },
            { { Gamemode::Any, value["p2"].as<Config>().unwrapOr(Config{}) } }
        };

        for (int i = 1; i < 9; i++) {
            auto gamemode = static_cast<Gamemode>(i);

            if (value.contains(fmt::format("p1-{}", i))) {
                ret.p1Config[gamemode] = value[fmt::format("p1-{}", i)].as<Config>().unwrapOr(Config{});
            }

            if (value.contains(fmt::format("p2-{}", i))) {
                ret.p2Config[gamemode] = value[fmt::format("p2-{}", i)].as<Config>().unwrapOr(Config{});
            }
        }

        return Ok(ret);
    }

};