#pragma once

#include "custom-types/shared/coroutine.hpp"
#include "unity.hpp"

namespace Breaktime {
    class BreaktimeDummy {
        public:
            void SpawnDummy();
            TMPro::TextMeshProUGUI* text = nullptr;
            UnityEngine::GameObject* screen = nullptr;
            HMUI::ImageView* image = nullptr;
        private:
            bool createdUI = false;
            void CreateScreen();
            custom_types::Helpers::Coroutine PlaySound();
    };
}
