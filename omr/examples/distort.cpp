#include <iostream>
#include <filesystem>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "tools/formgen/Layout/Layout.hpp"
#include "tools/formgen/Box/Box.hpp"
#include "utils/makefolder.hpp"
#include "tools/formgen/Qr/Qr.hpp"
#include "tools/formgen/Mark/Mark.hpp"
#include "tools/formgen/Answer/Answer.hpp"
#include "tools/formgen/Distort/Distort.hpp"

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/imgcodecs.hpp>

/**
 * @brief 
 * 
 * @param argc 안 넘겨주면 1, 하나이상 넘기면 2이상 
 * @param argv argv[0]은 현재  ./out/build/{arch}/debug/.exe로 실행, argv[1] 부터는 인자값을 넘겨줌
 * @return int 0 일 시, 정상 종료
 */
int main(int argc, char* argv[]) {
    std::filesystem::path directoryPath;

    directoryPath = std::filesystem::path(OMR_ROOT) / "samples/formgen"; // 프로젝트 폴더 기준
    if(argc > 1) {
        directoryPath = argv[1]; // 기본 경로를 패스로 지정
    }

    if (!createDirectories(directoryPath)) {
        return 1;
    }

    std::vector<Box> points = fiducials();
    printBoxs(points);

    std::vector<Box> fieldsBox = fields();
    printBoxs(fieldsBox);

    cv::Mat img(height, width, CV_8UC1, cv::Scalar(255));
    for (const Box& p : points) {
        cv::rectangle(img, p.rect, cv::Scalar(0), cv::FILLED);
    }
    for(const Box& c : fieldsBox) {
        cv::rectangle(img, c.rect, cv::Scalar(0), 2);

        cv::Point labelPos(c.rect.x, c.rect.y - 10);
        cv::putText(img, c.id, labelPos, cv::FONT_HERSHEY_SIMPLEX, 0.8, cv::Scalar(0), 2);
    }

    cv::Mat qr = makeQr("OMR-FORM-001");
    cv::Rect qrRect(1300, 220, qr.cols, qr.rows);
    qr.copyTo(img(qrRect)); // img의 qrRect 영역에 붙여넣기
    std::cout << "qr " << qrRect << std::endl;

    if (!cv::imwrite((directoryPath / "form_blank.png").string(), img)) {
        std::cout << "failed!" << std::endl;
        return 1;
    }

    Box qrBox{"qr", "qr", qrRect};
    if (!saveLayout(directoryPath / "layout.json", points, fieldsBox, qrBox)) {
        std::cout << "layout failed!" << std::endl;
        return 1;
    }

    std::set<std::string> checked{"Q1", "Q3", "Q7", "sign"}; // 표시할 칸

    cv::Mat marked = img.clone();
    for (const Box& c : fieldsBox) {
        if (checked.count(c.id) > 0) {
            if (c.type == "check") {
                drawCheck(marked, c.rect);
            } else {
                drawScribble(marked, c.rect);
            }
        }
    }

    std::vector<std::pair<std::string, cv::Mat>> images{
        {"form_marked", marked},
        {"form_rot_p3", rotateImage(marked, 3)},
        {"form_rot_m3", rotateImage(marked, -3)},
        {"form_rot_180", rotateImage(marked, 180)},
        {"form_blur", blurImage(marked)},
        {"form_noise", addNoise(marked)},
    };

    for (const auto& [name, image] : images) {
        std::string pngName = name + ".png";
        if (!cv::imwrite((directoryPath / pngName).string(), image)) {
            std::cout << name << " image failed!" << std::endl;
            return 1;
        }
        if (!saveAnswer(directoryPath / (name + ".json"), pngName, fieldsBox, checked)) {
            std::cout << name << " answer failed!" << std::endl;
            return 1;
        }
    }

    std::cout << "success!" << std::endl;
    return 0;
}