#pragma once

#include<string>
#include <vector>

#include<opencv2/core.hpp>

constexpr int width = 1654;   // A4 폭
constexpr int height = 2339;  // A4 높이
constexpr int pointSize = 60; // 기준점 크기
constexpr int margin = 80; // 여백

struct A4Point {
    std::string id;
    std::string type;
    cv::Rect rect;
};

std::vector<A4Point> point();

void printPoints(const std::vector<A4Point>& points);