#include "Breaktime/BreaktimeManager.hpp"
#include "PluginConfig.hpp"
#include "main.hpp"

#include "GlobalNamespace/BeatmapDataItem.hpp"
#include "GlobalNamespace/NoteData.hpp"
#include "System/Collections/Generic/LinkedList_1.hpp"
#include "System/Collections/Generic/LinkedListNode_1.hpp"

#include <algorithm>
#include <vector>

using namespace GlobalNamespace;

namespace Breaktime {
    void BreaktimeManager::Initialize(IReadonlyBeatmapData* data) {
        breaks.clear();
        if (!data) return;

        std::vector<NoteData*> notes;
        auto list = data->get_allBeatmapDataItems();
        for (auto node = list->get_First(); node; node = node->get_Next()) {
            BeatmapDataItem* item = node->get_Value();
            if (reinterpret_cast<Il2CppObject*>(item)->klass == classof(NoteData*))
                notes.push_back(reinterpret_cast<NoteData*>(item));
        }

        std::sort(notes.begin(), notes.end(), [](NoteData* a, NoteData* b) { return a->get_time() < b->get_time(); });

        for (std::size_t i = 0; i + 1 < notes.size(); i++) {
            auto first = notes[i];
            auto second = notes[i + 1];
            if (second->get_time() - first->get_time() > getPluginConfig().minTime.GetValue()) {
                breaks.insert({std::make_tuple(static_cast<int>(first->get_noteLineLayer()), first->get_lineIndex(), first->get_time()), second->get_time()});
            }
        }
        PaperLogger.info("Found {} breaks", breaks.size());
    }

    void BreaktimeManager::NoteCut(NoteController* noteController) {
        NoteEnded(noteController);
    }

    void BreaktimeManager::NoteEnded(NoteController* noteController) {
        if (!noteController) return;
        auto note = noteController->get_noteData();
        if (!note) return;
        auto found = breaks.find(std::make_tuple(static_cast<int>(note->get_noteLineLayer()), note->get_lineIndex(), note->get_time()));
        if (found != breaks.end() && breakDetected) breakDetected(found->second);
    }
}
