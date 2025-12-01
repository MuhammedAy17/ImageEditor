cmake_minimum_required(VERSION 3.28)
project(Image_Editor)

set(CMAKE_CXX_STANDARD 17)

include_directories(${CMAKE_SOURCE_DIR}/ThirdParty)


add_executable(Image_Editor main.cpp
        Image.h
        Image.cpp
        Filter.h
        ConvolutionFilter.h
        ConvolutionFilter.cpp
        BoxBlurFilter.h
        BoxBlurFilter.cpp
        SobelFilter.h
        SobelFilter.cpp
        SharpenFilter.h
        SharpenFilter.cpp
        Adjustments.h
        Adjustments.cpp
        Editor.h
        Editor.cpp
)
