#include <iostream>
#include "Box.hpp"

std::vector<Box> fiducials() {
    cv::Rect leftTop(margin, margin, pointSize, pointSize); // x, y, w, h
    cv::Rect rightTop(width - margin - pointSize, margin, pointSize, pointSize);
    cv::Rect rightBottom(width - margin - pointSize, height - margin - pointSize, pointSize, pointSize);
    cv::Rect leftBottom(margin, height - margin - pointSize, pointSize, pointSize);

    std::vector<Box> boxs{
        {"fid-0", "fiducial", leftTop},
        {"fid-1", "fiducial", rightTop},
        {"fid-2", "fiducial", rightBottom},
        {"fid-3", "fiducial", leftBottom},
    };
    
    return boxs;
}

std::vector<Box> fields() {
    
    std::vector<Box> boxs;

    constexpr int rowCount = 2;
    constexpr int colCount = 5;
    for(int row = 0; row < rowCount; row++) {
        for(int col = 0; col < colCount; col++) {
            int number = row * colCount + col + 1;
            int x = 200 + col * 240;
            int y = 500 + row * 120;

            boxs.push_back({"Q" + std::to_string(number), "check", cv::Rect(x, y, 40, 40)});
        }
    }

    boxs.push_back({"sign", "sign", cv::Rect(200, 800, 500, 150)});
    boxs.push_back({"write", "write", cv::Rect(800, 800, 600, 150)});

    return boxs;
}

void printBoxs(const std::vector<Box>& points) {
    for (const Box& p : points) {
        std::cout << p.id << " " << p.type << " " << p.rect << std::endl;
    }
}
