#include <iostream>
#include <filesystem>

#include "Point.hpp"
#include "makefolder.cpp"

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

    directoryPath = "samples/formgen"; // 기본 경로를 패스로 지정
    if(argc > 1) {
        directoryPath = argv[1]; // 기본 경로를 패스로 지정
    }

    createDirectories(directoryPath);
    
    std::vector<A4Point> points();
    printPoints(points());
}