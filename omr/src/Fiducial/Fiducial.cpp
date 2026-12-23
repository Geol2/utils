#include "Fiducial.hpp"

#include <algorithm>
#include <opencv2/imgproc.hpp>

std::vector<cv::Point2d> findFiducials(const cv::Mat& gray) {
    // 1. 흑백으로 나누기: 검은 부분을 255로
    cv::Mat binary;
    cv::threshold(gray, binary, 0, 255, cv::THRESH_BINARY_INV | cv::THRESH_OTSU);

    // 2. 붙어 있는 검은 덩어리 찾기
    cv::Mat labels, stats, centers;
    int count = cv::connectedComponentsWithStats(binary, labels, stats, centers);

    // 3. 크기와 모양으로 기준점만 고르기
    std::vector<cv::Point2d> found;
    for (int i = 1; i < count; i++) { // 0번은 배경
        int w = stats.at<int>(i, cv::CC_STAT_WIDTH);
        int h = stats.at<int>(i, cv::CC_STAT_HEIGHT);
        int area = stats.at<int>(i, cv::CC_STAT_AREA);

        bool sizeOk = w >= 45 && w <= 80 && h >= 45 && h <= 80;
        bool filled = area > w * h * 0.8;
        if (sizeOk && filled) {
            found.push_back(cv::Point2d(centers.at<double>(i, 0), centers.at<double>(i, 1)));
        }
    }

    if (found.size() != 4) {
        return {};
    }

    // 4. 순서 맞추기
    auto bySum = [](const cv::Point2d& a, const cv::Point2d& b) { return a.x + a.y < b.x + b.y; };
    auto byDiff = [](const cv::Point2d& a, const cv::Point2d& b) { return a.x - a.y < b.x - b.y; };

    return {
        *std::min_element(found.begin(), found.end(), bySum),  // 왼쪽 위
        *std::max_element(found.begin(), found.end(), byDiff), // 오른쪽 위
        *std::max_element(found.begin(), found.end(), bySum),  // 오른쪽 아래
        *std::min_element(found.begin(), found.end(), byDiff), // 왼쪽 아래
    };
}