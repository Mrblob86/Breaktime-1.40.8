#pragma once

#include "custom-types/shared/macros.hpp"
#include "custom-types/shared/coroutine.hpp"
#include "UnityEngine/MonoBehaviour.hpp"
#include "UnityEngine/GameObject.hpp"
#include "UnityEngine/AudioSource.hpp"
#include "UnityEngine/AudioClip.hpp"
#include "UnityEngine/Sprite.hpp"
#include "GlobalNamespace/AudioTimeSyncController.hpp"
#include "HMUI/ImageView.hpp"
#include "TMPro/TextMeshProUGUI.hpp"
#include "Breaktime/BreaktimeManager.hpp"

DECLARE_CLASS_CODEGEN(Breaktime, BreaktimeModule, UnityEngine::MonoBehaviour) {
    DECLARE_INSTANCE_FIELD(bool, breakHappening);
    DECLARE_INSTANCE_FIELD(UnityEngine::GameObject*, screen);
    DECLARE_INSTANCE_FIELD(UnityEngine::AudioSource*, audioSource);
    DECLARE_INSTANCE_FIELD(GlobalNamespace::AudioTimeSyncController*, audioController);
    DECLARE_INSTANCE_FIELD(HMUI::ImageView*, image);
    DECLARE_INSTANCE_FIELD(TMPro::TextMeshProUGUI*, text);
    DECLARE_INSTANCE_METHOD(void, Start);

    public:
        BreaktimeManager* manager;
        void Setup(BreaktimeManager* manager, GlobalNamespace::AudioTimeSyncController* controller);
        void ModifyVisuals();
        void CreateScreen();
        void BreakDetected(float timeForNextNote);
        void SetupVisuals(UnityEngine::Sprite* sprite, UnityEngine::AudioClip* clip);
        custom_types::Helpers::Coroutine StartBreak(float time);
        custom_types::Helpers::Coroutine UpdateText(float endPoint);
        custom_types::Helpers::Coroutine HandleBreak(float time, UnityEngine::Sprite* sprite, UnityEngine::AudioClip* clip);
};
