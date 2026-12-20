cmake_minimum_required(VERSION 3.16)
project(Task1 LANGUAGES CXX)
find_package(OpenCV REQUIRED COMPONENTS core imgproc highgui videoio imgcodecs)
add_executable(task1
    src/main.cpp
    src/detector.cpp
    src/draw.cpp
    src/video.cpp
)
target_compile_features(task1 PRIVATE cxx_std_17)
target_include_directories(task1 PRIVATE include ${OpenCV_INCLUDE_DIRS})
target_link_libraries(task1 PRIVATE ${OpenCV_LIBS})
configure_file(three.png three.png COPYONLY)
