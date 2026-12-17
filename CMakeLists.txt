cmake_minimum_required(VERSION 3.16)
project(texture_analysis LANGUAGES CXX)

find_package(OpenCV REQUIRED COMPONENTS core imgcodecs)

add_executable(analyze main.cpp analysis.cpp)
target_compile_features(analyze PRIVATE cxx_std_17)
target_link_libraries(analyze PRIVATE ${OpenCV_LIBS})
