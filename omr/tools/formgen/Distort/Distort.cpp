#include "Distort.hpp"

#include <opencv2/imgproc.hpp>

// 가운데를 기준으로 회전 (양수: 시계 반대 방향)
cv::Mat rotateImage(const cv::Mat& img, double angle) {
    cv::Point2f center((img.cols - 1) / 2.0f, (img.rows - 1) / 2.0f);
    cv::Mat matrix = cv::getRotationMatrix2D(center, angle, 1.0);

    cv::Mat result;
    cv::warpAffine(img, result, matrix, img.size(), cv::INTER_LINEAR,
                   cv::BORDER_CONSTANT, cv::Scalar(255)); // 빈 곳은 흰색
    return result;
}

cv::Mat blurImage(const cv::Mat& img) {
    cv::Mat result;
    cv::GaussianBlur(img, result, cv::Size(5, 5), 0);
    return result;
}

cv::Mat addNoise(const cv::Mat& img) {
    cv::RNG rng(1234); // 시드 고정: 항상 같은 잡음
    cv::Mat noise(img.size(), CV_16SC1); // 음수도 담는 타입
    rng.fill(noise, cv::RNG::NORMAL, 0, 20);

    cv::Mat result;
    cv::add(img, noise, result, cv::noArray(), CV_8U);
    return result;
}