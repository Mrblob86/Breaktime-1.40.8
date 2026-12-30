#include "main.hpp"
#include "PluginConfig.hpp"
#include "UI/BreaktimeFlowCoordinator.hpp"
#include "bsml/shared/BSML.hpp"
#include "custom-types/shared/register.hpp"

static modloader::ModInfo modInfo{MOD_ID, VERSION, 0};

extern "C" __attribute__((visibility("default"))) void setup(CModInfo* info) {
    info->id = MOD_ID;
    info->version = VERSION;
    info->version_long = 0;
    getPluginConfig().Init(modInfo);
}

extern "C" __attribute__((visibility("default"))) void late_load() {
    il2cpp_functions::Init();
    BSML::Init();
    custom_types::Register::AutoRegister();
    BSML::Register::RegisterSettingsMenu<Breaktime::UI::BreaktimeFlowCoordinator*>("Breaktime");
    Breaktime::Hooks::BreaktimeHooks();
    PaperLogger.info("Installed all hooks!");
}
