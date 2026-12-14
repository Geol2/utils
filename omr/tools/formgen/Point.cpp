#include <iostream>
#include "Point.hpp"

#include <opencv2/imgproc.hpp>

std::vector<A4Point> point() {
    cv::Rect leftTop(margin, margin, pointSize, pointSize); // x, y, w, h
    cv::Rect rightTop(width - margin - pointSize, margin, pointSize, pointSize);
    cv::Rect rightBottom(width - margin - pointSize, height - margin - pointSize, pointSize, pointSize);
    cv::Rect leftBottom(margin, height - margin - pointSize, pointSize, pointSize);

    std::vector<A4Point> points{
        {"fid-0", "fiducial", leftTop},
        {"fid-1", "fiducial", rightTop},
        {"fid-2", "fiducial", rightBottom},
        {"fid-3", "fiducial", leftBottom},
    };
    
    return points;
}

void printPoints(const std::vector<A4Point>& points) {
    for (const A4Point& p : points) {
        std::cout << p.id << " " << p.type << " " << p.rect << std::endl;
    }
}
