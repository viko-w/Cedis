#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <sys/types.h>
#include <vector>

namespace cedis {
    std::string getFileContents(const char* filename);

    std::vector<uint8_t> getFileBytes(const char* filename, std::optional<size_t> offsetBytes = NULL, std::optional<size_t> readLenght = NULL);
}