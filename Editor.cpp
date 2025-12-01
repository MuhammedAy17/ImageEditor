//
// Created by Muham on 5/13/2025.
//

#include "ThirdParty/json.hpp"
#include "Editor.h"
#include <fstream>
#include "BoxBlurFilter.h"
#include "SobelFilter.h"
#include "SharpenFilter.h"
#include "adjustments.h"
#include <iostream>

using json = nlohmann::json;

void Editor::loadJson(const string &path) {
    //open the file
    ifstream in(path);
    if (!in) throw runtime_error("Cannot open config: " + path);
    //parse
    json j; in >> j;

    //assure an input path to image is found in JSON file
    if (!j.contains("input")) throw runtime_error("Config must contain 'input' field");
    m_inputPath = j.at("input").get<string>();

    //assure an output or display option are in the JSON file
    if (j.contains("output"))  m_outputPath = j.at("output").get<string>();
    if (j.contains("display")) m_isDisplay = j.at("display").get<bool>();
    if (m_outputPath.empty() && !m_isDisplay)
        throw runtime_error("Config must specify 'output' or 'display' or both");

    // load image
    m_img = Image::load(m_inputPath);

    // parse operations
    if (j.contains("operations")) {
        for (const auto& op : j["operations"]) {
            string type = op.at("type").get<string>();
            //No need for Validations because we clamp and bound the values
            if (type == "box") {
                //parse parameters
                int w = op.value("width", 3);// if found use it else use 3
                if (w <= 0)  throw runtime_error("box width must be > 0");
                int h = op.value("height", 3);// if found use it else use 3
                if (h <= 0)  throw runtime_error("box height must be > 0");
                m_filters.push_back(make_unique<BoxBlurFilter>(w, h));
            } else if (type == "sobel") {
                // we Require no parameters for Sobel
                m_filters.push_back(make_unique<SobelFilter>());
            } else if (type == "sharpen") {
                float tmp = op.value("amount", 1.0f);// if found use it else use 1
                float a = op.value("alpha", tmp);
                int   r = op.value("radius", 2);// if radius found use it else use 2
                m_filters.push_back(make_unique<SharpenFilter>(a, r));
            } else if (type == "brightness") {
                float v = op.value("value", 0.f);
                m_filters.push_back(make_unique<Brightness>(v));
            } else if (type == "contrast") {
                float v = op.value("value", 0.f);
                m_filters.push_back(make_unique<Contrast>(v));
            } else if (type == "saturation") {
                float v = op.value("value", 0.f);
                m_filters.push_back(make_unique<Saturation>(v));
            } else {
                throw runtime_error("Unknown operation type: " + type);
            }
        }
    }
}

void Editor::process() {
    for (const auto& filter : m_filters){
        filter->apply(m_img);
    }
    if (!m_outputPath.empty()) {
        m_img.save(m_outputPath);
        cout << "Saved: " << m_outputPath << endl;
    }
    if (m_isDisplay) {
        // Minimal cross‑platform display: save to temp and open.
#ifdef _WIN32
        string tmp = "_preview.png";
        m_img.save(tmp);
        system(("start " + tmp).c_str());
#else
        const string tmp = "/tmp/preview.png";
        m_img.save(tmp);
        system(("xdg-open " + tmp + " &").c_str());
#endif
    }
}


