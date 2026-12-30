#pragma once

#include "UnityEngine/UI/HorizontalLayoutGroup.hpp"
#include "UnityEngine/Transform.hpp"
#include "UnityEngine/UI/Button.hpp"

namespace UIUtils {
    UnityEngine::UI::HorizontalLayoutGroup* CreateHeader(UnityEngine::Transform* parent);
    void SkewButton(UnityEngine::UI::Button* button, float skew);
}
