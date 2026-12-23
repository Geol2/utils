#pragma once

#include <filesystem>
#include <vector>

#include "tools/formgen/Box/Box.hpp"

bool saveLayout(const std::filesystem::path& path,
                const std::vector<Box>& fiducials,
                const std::vector<Box>& fields,
                const Box& qr);