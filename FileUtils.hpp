#pragma once

#include <string>

#include <string>
#include <string_view>
#include <vector>

namespace FileUtils {
    bool isImageFile(std::string path);
    std::string RemoveExtension(std::string path);
    std::string GetFileName(std::string path, bool removeExtension);
    std::vector<std::string> getFiles(std::string_view path);
    bool isOGGFile(std::string path);
}
