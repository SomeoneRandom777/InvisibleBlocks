
#include "mod/MyMod.h"

#include <filesystem>

#include <pl/Mod.hpp>

namespace clange_me {

InvisibleBlocksMod &InvisibleBlocksMod::instance() {
    static InvisibleBlocksMod instance;
    return instance;
}

InvisibleBlocksMod::InvisibleBlocksMod() : mSelf(*ll::mod::NativeMod::current()) {}

bool InvisibleBlocksMod::load() {
    auto &self = getSelf();
    self.getLogger().debug("Loading...");

    std::error_code ec;

    std::filesystem::create_directories(self.getDataDir(), ec);
    if (ec) {
        self.getLogger().error(
            "Failed to create data directory: {}",
            ec.message()
        );
        return false;
    }

    std::filesystem::create_directories(self.getConfigDir(), ec);
    if (ec) {
        self.getLogger().error(
            "Failed to create config directory: {}",
            ec.message()
        );
        return false;
    }

    mConfigFile.emplace();

    if (!mConfigFile->load()) {
        self.getLogger().warn("Failed to load typed config");
        return false;
    }

    mConfig = mConfigFile->value();

    self.getLogger().info(
        "Loaded {} from {}",
        self.getName(),
        self.getModDir().string()
    );

    return true;
}

bool InvisibleBlocksMod::enable() {
    auto &self = getSelf();

    self.getLogger().debug("Enabling...");

    if (!mConfig.enabled) {
        self.getLogger().info("InvisibleBlocks is disabled");
        return true;
    }

    self.getLogger().info(
        "InvisibleBlocks enabled. {} blocks configured as visible.",
        mConfig.visibleBlocks.size()
    );

    for (const auto &block : mConfig.visibleBlocks) {
        self.getLogger().debug("Visible block: {}", block);
    }

    return true;
}

bool InvisibleBlocksMod::disable() {
    getSelf().getLogger().debug("Disabling...");
    return true;
}

bool InvisibleBlocksMod::unload() {
    getSelf().getLogger().debug("Unloading...");

    mConfigFile.reset();

    return true;
}

} // namespace clange_me
