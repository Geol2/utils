#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/imgcodecs.hpp>

#include "src/Align/Align.hpp"
#include "src/Fiducial/Fiducial.hpp"
#include "src/Form/Form.hpp"

int main() {
    std::filesystem::path folder = std::filesystem::path(OMR_ROOT) / "samples/formgen";
    std::vector<std::string> names{
        "form_marked", "form_rot_p3", "form_rot_m3", "form_rot_180", "form_blur", "form_noise",
    };

    Form form;
    if (!loadForm(folder / "layout.json", form)) {
        return 1;
    }

    std::filesystem::path outFolder = std::filesystem::path(OMR_ROOT) / "samples/result";
    std::filesystem::create_directories(outFolder);

    for (const std::string& name : names) {
        cv::Mat gray = cv::imread((folder / (name + ".png")).string(), cv::IMREAD_GRAYSCALE);
        if (gray.empty()) {
            std::cout << name << " image open failed!" << std::endl;
            return 1;
        }

        std::vector<cv::Point2d> points = findFiducials(gray);
        if (points.empty()) {
            std::cout << name << " fiducials not found!" << std::endl;
            continue; // 다음 이미지로
        }

        cv::Mat aligned = alignImage(gray, points, form);
        cv::imwrite((outFolder / (name + ".png")).string(), aligned);

        // 편 이미지에서 다시 찾아 확인
        std::cout << name << ":";
        for (const cv::Point2d& p : findFiducials(aligned)) {
            std::cout << " (" << p.x << ", " << p.y << ")";
        }
        std::cout << std::endl;
    }
    return 0;
}