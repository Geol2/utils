#include "Mark.hpp"

#include <cmath>
#include <vector>

#include <opencv2/imgproc.hpp>

void drawCheck(cv::Mat& img, const cv::Rect& box) {
    cv::Point start(box.x + 8, box.y + 20);   // 왼쪽 시작점
    cv::Point bottom(box.x + 17, box.y + 31); // 아래 꺾이는 점
    cv::Point end(box.x + 32, box.y + 9);     // 오른쪽 위 끝점

    cv::line(img, start, bottom, cv::Scalar(0), 4);
    cv::line(img, bottom, end, cv::Scalar(0), 4);
}

void drawScribble(cv::Mat& img, const cv::Rect& box) {
    int centerY = box.y + box.height / 2;

    std::vector<cv::Point> line;
    for (int x = box.x + 40; x <= box.x + box.width - 40; x += 4) {
        int y = centerY + static_cast<int>(40 * std::sin((x - box.x) * 0.06)); // 위아래 40px 물결
        line.push_back(cv::Point(x, y));
    }

    cv::polylines(img, line, false, cv::Scalar(0), 4); // false: 끝점을 시작점과 잇지 않음
}