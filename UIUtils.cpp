#include "Utils/UIUtils.hpp"
#include "unity.hpp"
#include "HMUI/CurvedCanvasSettingsHelper.hpp"
#include "bsml/shared/BSML/Components/Backgroundable.hpp"

using namespace UnityEngine::UI;
using namespace HMUI;

namespace UIUtils {
    HorizontalLayoutGroup* CreateHeader(UnityEngine::Transform* parent) {
        VerticalLayoutGroup* vertical = BSML::Lite::CreateVerticalLayoutGroup(parent);
        vertical->get_rectTransform()->set_anchoredPosition({0.0f, 45.0f});
        HorizontalLayoutGroup* horizontal = BSML::Lite::CreateHorizontalLayoutGroup(vertical->get_transform());

        auto layout = GetLayout(horizontal->get_gameObject());
        layout->set_preferredHeight(10);
        layout->set_preferredWidth(100);

        BSML::Backgroundable* background = horizontal->get_gameObject()->AddComponent<BSML::Backgroundable*>();
        background->ApplyBackground("panel-top");
        background->ApplyAlpha(1.0f);

        ImageView* imageView = background->get_gameObject()->GetComponentInChildren<ImageView*>();
        imageView->_gradient = true;
        imageView->_gradientDirection = ImageView::GradientDirection::Horizontal;
        imageView->set_color(UnityEngine::Color(1, 1, 1, 1));
        imageView->set_color0(UnityEngine::Color(0.0f, 0.37f, 0.5f, 1));
        imageView->set_color1(UnityEngine::Color(0.0f, 0.37f, 0.5f, 0));
        imageView->_curvedCanvasSettingsHelper->Reset();

        return horizontal;
    }

    void SkewButton(Button* button, float skew) {
        for (auto image : button->GetComponentsInChildren<ImageView*>()) {
            image->_skew = skew;
        }
    }
}
