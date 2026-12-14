#include <filesystem>

void createDirectories(std::filesystem::path path) {
    std::filesystem::create_directories(path);;
}