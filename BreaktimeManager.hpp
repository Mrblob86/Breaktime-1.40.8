#pragma once

#include "GlobalNamespace/NoteController.hpp"
#include "GlobalNamespace/NoteLineLayer.hpp"
#include "GlobalNamespace/IReadonlyBeatmapData.hpp"

#include <functional>
#include <map>
#include <tuple>

namespace Breaktime {
    class BreaktimeManager {
        public:
            void Initialize(GlobalNamespace::IReadonlyBeatmapData* data);
            void NoteCut(GlobalNamespace::NoteController* noteController);
            void NoteEnded(GlobalNamespace::NoteController* noteController);
            std::function<void(float)> breakDetected;
        private:
            // note before a break -> time of the note that ends it
            std::map<std::tuple<int, int, float>, float> breaks;
    };
}
