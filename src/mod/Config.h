
#pragma once

#include <string>
#include <string_view>
#include <vector>

#include <pl/Config.hpp>

namespace clange_me {

struct ModConfig {
    int version = 1;

    bool enabled = true;

    std::vector<std::string> visibleBlocks = {
        "minecraft:stone",
        "minecraft:deepslate",
        "minecraft:iron_ore",
        "minecraft:gold_ore",
        "minecraft:diamond_ore",
        "minecraft:emerald_ore",
        "minecraft:coal_ore",
        "minecraft:ancient_debris"
    };
};

nlohmann::json makeDefaultConfigJson();
nlohmann::json makeConfigSchemaJson();

} // namespace clange_me

template <> struct pl::config::Schema<clange_me::ModConfig> {
    static constexpr std::string_view title = "InvisibleBlocks";
    static constexpr std::string_view description =
        "Configuration for invisible blocks.";

    static constexpr FieldSchema field(std::string_view name) {
        if (name == "version")
            return {.title = "Version", .readOnly = true};

        if (name == "enabled")
            return {
                .title = "Enable InvisibleBlocks",
                .description = "Activates or disables the effect."
            };

        if (name == "visibleBlocks")
            return {
                .title = "Visible Blocks",
                .description =
                    "Block identifiers that should remain visible."
            };

        return {};
    }
};
