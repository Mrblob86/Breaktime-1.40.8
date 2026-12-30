#pragma once

#include "config-utils/shared/config-utils.hpp"
#include "UnityEngine/Color.hpp"

DECLARE_CONFIG(PluginConfig) {
    CONFIG_VALUE(Enabled, bool, "Mod Enabled", true);
    CONFIG_VALUE(minTime, float, "Minimum Time for a break", 4.0f);
    CONFIG_VALUE(SoundEnabled, bool, "Sound Enabled", true);
    CONFIG_VALUE(ShowText, bool, "Text Enabled", true);
    CONFIG_VALUE(ImageOpacity, float, "Image Opacity", 1.0f);
    CONFIG_VALUE(ScaleX, float, "Image ScaleX", 1.0f);
    CONFIG_VALUE(ScaleY, float, "Image ScaleY", 1.0f);
    CONFIG_VALUE(FadeOut, bool, "Fade Out", true);
    CONFIG_VALUE(TextColor, UnityEngine::Color, "Text Color", UnityEngine::Color(1, 1, 1, 1));
    CONFIG_VALUE(ImageColor, UnityEngine::Color, "Image Color", UnityEngine::Color(1, 1, 1, 1));
    CONFIG_VALUE(ImagePath, std::string, "Image Path", "/sdcard/ModData/com.beatgames.beatsaber/Mods/BreakTime/Icons/check.png");
    CONFIG_VALUE(SoundPath, std::string, "Sound Path", "/sdcard/ModData/com.beatgames.beatsaber/Mods/BreakTime/Sounds/sound.ogg");
};
