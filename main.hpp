#pragma once

#include "scotland2/shared/modloader.h"
#include "beatsaber-hook/shared/utils/logging.hpp"
#include "beatsaber-hook/shared/utils/il2cpp-utils.hpp"
#include "beatsaber-hook/shared/utils/hooking.hpp"
#include "paper2_scotland2/shared/logger.hpp"

inline constexpr auto PaperLogger = Paper::ConstLoggerContext("breaktime");

namespace Breaktime {
    namespace Hooks {
        void BreaktimeHooks();
    }
}
