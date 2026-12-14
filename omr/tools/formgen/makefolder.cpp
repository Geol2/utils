#include <filesystem>

int createDirectories(std::filesystem::path path) {
    std::filesystem::create_directories(path);

    return 0;
}