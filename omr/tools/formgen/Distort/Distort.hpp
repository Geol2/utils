#pragma once

#include <opencv2/core.hpp>

cv::Mat rotateImage(const cv::Mat& img, double angle);
cv::Mat blurImage(const cv::Mat& img);
cv::Mat addNoise(const cv::Mat& img);