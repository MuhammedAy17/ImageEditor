# Image Editor – C++ Assignment

## Overview

This is a lightweight image editing system written in modern C++. It supports a range of filters and adjustments using a clean object-oriented design. All image operations are configured via JSON input.

### Supported Features:

- Box Blur
- Sharpening
- Sobel Edge Detection
- Brightness, Contrast, Saturation
- JSON-driven input/output
- Optional image preview

---

## How to Build:
-Option 1: Using `build.bat`
-Option 2: Using `make , make clean`

## How to Run:
- ./image_editor --config config.json ( Where config.json is the input file )

## How to Run Tests:
-Place input.jpg in tests/
-Place all input json files in tests/
-run ./run_tests.bat

## Example JSON Test:
{
  "input": "tests/input.jpg",
  "output": "output/blurred.png",
  "display": true,
  "operations": [
    { "type": "box", "width": 5, "height": 5 },
    { "type": "contrast", "value": 0.4 }
  ]
}

## Project Structure:

ImageEditor/
├── Image.cpp / .h
├── Editor.cpp / .h
├── Filter.h
├── box_blur.cpp / .h
├── sharpen.cpp / .h
├── sobel.cpp / .h
├── adjustments.cpp / .h
├── convolution_filter.cpp / .h
├── main.cpp
├── ThirdParty/
│   ├── stb_image.h
│   └── stb_image_write.h
├── tests/
│   ├── input.jpg
│   ├── test_boxblur_basic.json
│   ├── test_adjustments_all.json
│   └── ... (other JSON test cases)
├── output/                
├── build.bat              
├── run_tests.bat          
├── image_editor.exe       
├── README.md              





