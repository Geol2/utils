#include <iostream>
#include <filesystem>
#include "makefolder.hpp"

int createDirectories(const std::filesystem::path& p) {
    std::error_code ec;
    std::filesystem::create_directories(p, ec);
    if (ec) {
        std::cerr << "create_directories failed : " << p << " - " << ec.message() << '\n';
        return false;
    }
    return std::filesystem::is_directory(p);
}