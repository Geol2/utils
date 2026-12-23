#pragma once

#include <filesystem>
#include <set>
#include <string>
#include <vector>

#include "tools/formgen/Box/Box.hpp"

bool saveAnswer(const std::filesystem::path& path,
                const std::string& imageName,
                const std::vector<Box>& fields,
                const std::set<std::string>& checked);