#include "UI/BreaktimeFlowCoordinator.hpp"
#include "bsml/shared/Helpers/creation.hpp"
#include "System/Action.hpp"

DEFINE_TYPE(Breaktime::UI, BreaktimeFlowCoordinator);

using namespace HMUI;

namespace Breaktime::UI {
    void BreaktimeFlowCoordinator::DidActivate(bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling) {
        if (firstActivation) {
            imageSelectionView = BSML::Helpers::CreateViewController<ImageSelectionViewController*>();
            soundSelectionView = BSML::Helpers::CreateViewController<SoundSelectionViewController*>();
            settingsView = BSML::Helpers::CreateViewController<SettingsViewController*>();

            SetTitle("Breaktime", ViewController::AnimationType::Out);
            set_showBackButton(true);
            ProvideInitialViewControllers(settingsView, soundSelectionView, imageSelectionView, nullptr, nullptr);
        }
    }

    void BreaktimeFlowCoordinator::BackButtonWasPressed(ViewController* topViewController) {
        _parentFlowCoordinator->DismissFlowCoordinator(this, ViewController::AnimationDirection::Horizontal, nullptr, false);
    }
}
