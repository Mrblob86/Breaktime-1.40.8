#include "main.hpp"
#include "PluginConfig.hpp"
#include "Breaktime/BreaktimeManager.hpp"
#include "Breaktime/BreaktimeModule.hpp"

#include "GlobalNamespace/AudioTimeSyncController.hpp"
#include "GlobalNamespace/BeatmapCallbacksController.hpp"
#include "GlobalNamespace/BeatmapCallbacksUpdater.hpp"
#include "GlobalNamespace/BeatmapObjectManager.hpp"
#include "GlobalNamespace/MenuTransitionsHelper.hpp"
#include "GlobalNamespace/NoteController.hpp"
#include "GlobalNamespace/NoteCutInfo.hpp"
#include "System/Action_1.hpp"
#include "Zenject/DiContainer.hpp"

#include <memory>

using namespace Breaktime;
using namespace GlobalNamespace;
using namespace UnityEngine;

static std::shared_ptr<BreaktimeManager> manager;

MAKE_HOOK_MATCH(NoteController_SendNoteWasCutEvent, &NoteController::SendNoteWasCutEvent, void,
                NoteController* self, ByRef<NoteCutInfo> noteCutInfo) {
    if (getPluginConfig().Enabled.GetValue() && manager) manager->NoteCut(self);
    NoteController_SendNoteWasCutEvent(self, noteCutInfo);
}

MAKE_HOOK_MATCH(BeatmapObjectManager_HandleNoteControllerNoteWasMissed, &BeatmapObjectManager::HandleNoteControllerNoteWasMissed, void,
                BeatmapObjectManager* self, NoteController* noteController) {
    if (getPluginConfig().Enabled.GetValue() && manager) manager->NoteEnded(noteController);
    BeatmapObjectManager_HandleNoteControllerNoteWasMissed(self, noteController);
}

MAKE_HOOK_MATCH(AudioTimeSyncController_StartSong, &AudioTimeSyncController::StartSong, void,
                AudioTimeSyncController* self, float startTimeOffset) {
    AudioTimeSyncController_StartSong(self, startTimeOffset);

    manager.reset();
    if (!getPluginConfig().Enabled.GetValue()) return;

    auto updater = Object::FindObjectOfType<BeatmapCallbacksUpdater*>();
    if (!updater) return;

    manager = std::make_shared<BreaktimeManager>();
    manager->Initialize(updater->_beatmapCallbacksController->_beatmapData);

    // the object lives in the song scene, so it is cleaned up when the song ends
    auto obj = GameObject::New_ctor("Breaktime");
    BreaktimeModule* breaktime = obj->AddComponent<BreaktimeModule*>();
    breaktime->Setup(manager.get(), self);
    breaktime->Start();
}

MAKE_HOOK_MATCH(MenuTransitionsHelper_RestartGame, &MenuTransitionsHelper::RestartGame, void,
                MenuTransitionsHelper* self, System::Action_1<Zenject::DiContainer*>* finishCallback) {
    manager.reset();
    MenuTransitionsHelper_RestartGame(self, finishCallback);
}

void Breaktime::Hooks::BreaktimeHooks() {
    INSTALL_HOOK(PaperLogger, NoteController_SendNoteWasCutEvent);
    INSTALL_HOOK(PaperLogger, BeatmapObjectManager_HandleNoteControllerNoteWasMissed);
    INSTALL_HOOK(PaperLogger, AudioTimeSyncController_StartSong);
    INSTALL_HOOK(PaperLogger, MenuTransitionsHelper_RestartGame);
}
