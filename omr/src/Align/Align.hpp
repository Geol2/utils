#pragma once

#include <vector>
#include <opencv2/core.hpp>

#include "src/Form/Form.hpp"

cv::Mat alignImage(const cv::Mat& gray, const std::vector<cv::Point2d>& points, const Form& form);