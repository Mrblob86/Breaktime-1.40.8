#pragma once

#include "custom-types/shared/macros.hpp"
#include "HMUI/FlowCoordinator.hpp"
#include "HMUI/ViewController.hpp"
#include "UI/ViewControllers/ImageSelectionViewController.hpp"
#include "UI/ViewControllers/SoundSelectionViewController.hpp"
#include "UI/ViewControllers/SettingsViewController.hpp"

DECLARE_CLASS_CODEGEN(Breaktime::UI, BreaktimeFlowCoordinator, HMUI::FlowCoordinator) {
    DECLARE_OVERRIDE_METHOD_MATCH(void, DidActivate, &HMUI::FlowCoordinator::DidActivate, bool firstActivation, bool addedToHierarchy, bool screenSystemEnabling);
    DECLARE_OVERRIDE_METHOD_MATCH(void, BackButtonWasPressed, &HMUI::FlowCoordinator::BackButtonWasPressed, HMUI::ViewController* topViewController);

    DECLARE_INSTANCE_FIELD(Breaktime::UI::ImageSelectionViewController*, imageSelectionView);
    DECLARE_INSTANCE_FIELD(Breaktime::UI::SoundSelectionViewController*, soundSelectionView);
    DECLARE_INSTANCE_FIELD(Breaktime::UI::SettingsViewController*, settingsView);
};
