#pragma once

#include <filesystem>
#include <string>
#include <vector>

#include <opencv2/core.hpp>

struct Field {
    std::string id;
    std::string type;
    cv::Rect rect;
};

struct Form {
    cv::Size page;
    std::vector<Field> fiducials;
    std::vector<Field> fields;
    Field qr;
};

// layout.json을 읽어 form에 채움. 실패하면 false
bool loadForm(const std::filesystem::path& path, Form& form);