#include <iostream>

#include "tools/formgen/Box/Box.hpp"
#include "utils/makefolder.hpp"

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

    directoryPath = std::filesystem::path(OMR_ROOT) / "samples/examples/fiducials"; // 프로젝트 폴더 기준
    if(argc > 1) {
        directoryPath = argv[1]; // 기본 경로를 패스로 지정
    }

    if (!createDirectories(directoryPath)) {
        return 1;
    }

    std::vector<Box> points = fiducials();
    printBoxs(points);

    cv::Mat img(height, width, CV_8UC1, cv::Scalar(255));
    for (const Box& p : points) {
        cv::rectangle(img, p.rect, cv::Scalar(0), cv::FILLED);
    }

    if (!cv::imwrite((directoryPath / "example_fiducials.png").string(), img)) {
        std::cout << "failed!" << std::endl;
        return 1;
    }

    std::cout << "success!" << std::endl;
    return 0;
}