#pragma once

#include <vector>
#include <opencv2/core.hpp>

// 기준점 4개의 중심을 왼쪽 위, 오른쪽 위, 오른쪽 아래, 왼쪽 아래 순서로 반환
// 4개를 찾지 못하면 빈 목록을 반환
std::vector<cv::Point2d> findFiducials(const cv::Mat& gray);