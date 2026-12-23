#include "Align.hpp"

#include <opencv2/imgproc.hpp>

cv::Mat alignImage(const cv::Mat& gray, const std::vector<cv::Point2d>& points, const Form& form) {
    if(points.size() != 4 || form.fiducials.size() != 4) {
        return {};
    }

    std::vector<cv::Point2f> from; // 이미지에서 찾은 위치
    std::vector<cv::Point2f> to;   // 양식에서 있어야 할 위치
    for (int i = 0; i < 4; i++) {
        from.push_back(cv::Point2f(points[i]));

        const cv::Rect& r = form.fiducials[i].rect;
        to.push_back(cv::Point2f(r.x + (r.width - 1) / 2.0f, r.y + (r.height - 1) / 2.0f));
    }

    cv::Mat matrix = cv::getPerspectiveTransform(from, to);

    cv::Mat result;
    cv::warpPerspective(gray, result, matrix, form.page, cv::INTER_LINEAR,
                        cv::BORDER_CONSTANT, cv::Scalar(255));
    return result;
}