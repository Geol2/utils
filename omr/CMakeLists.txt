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
add_library(FormCommon STATIC
    tools/formgen/Box/Box.cpp
    tools/formgen/Qr/Qr.cpp
    tools/formgen/Layout/Layout.cpp
    utils/makefolder.cpp
    tools/formgen/Mark/Mark.cpp
    tools/formgen/Answer/Answer.cpp
    tools/formgen/Distort/Distort.cpp
)
target_include_directories(FormCommon PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(FormCommon PUBLIC ${OpenCV_LIBS} ZXing::ZXing nlohmann_json::nlohmann_json)

add_executable(FormGen tools/formgen/main.cpp)
target_compile_definitions(FormGen PRIVATE OMR_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(FormGen PRIVATE FormCommon ZXing::ZXing nlohmann_json::nlohmann_json)

foreach(name fiducials fieldsBox qr mark answer distort)
    add_executable(example_${name} examples/${name}.cpp)
    target_compile_definitions(example_${name} PRIVATE OMR_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
    target_link_libraries(example_${name} PRIVATE FormCommon)
endforeach()

add_library(OmrCore STATIC
    src/Fiducial/Fiducial.cpp
    src/Form/Form.cpp
    src/Align/Align.cpp
)
target_include_directories(OmrCore PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(OmrCore PUBLIC ${OpenCV_LIBS} ZXing::ZXing nlohmann_json::nlohmann_json)

add_executable(OmrTest test/main.cpp)
target_compile_definitions(OmrTest PRIVATE OMR_ROOT="${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(OmrTest PRIVATE OmrCore)
