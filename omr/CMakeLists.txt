cmake_minimum_required(VERSION 3.21)

project(omr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(OpenCV CONFIG REQUIRED)
find_package(ZXing CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

# add_executable(FormGen 
    # tools/formgen/main.cpp
    # tools/formgen/Point.cpp 
    # tools/formgen/makeFolder.cpp
    # ...
# )
file(GLOB FORMGEN_SOURCES CONFIGURE_DEPENDS tools/formgen/*.cpp)
add_executable(FormGen ${FORMGEN_SOURCES})
target_link_libraries(FormGen PRIVATE ${OpenCV_LIBS} ZXing::ZXing nlohmann_json::nlohmann_json)

add_executable(OmrTest test/main.cpp)
target_link_libraries(OmrTest PRIVATE ${OpenCV_LIBS} ZXing::ZXing nlohmann_json::nlohmann_json)
