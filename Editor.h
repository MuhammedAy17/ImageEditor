//
// Created by Muham on 5/13/2025.
//

#ifndef IMAGE_EDITOR_EDITOR_H
#define IMAGE_EDITOR_EDITOR_H

#include "Filter.h"


class Editor {
public:
    Editor() = default;
    void loadJson(const string& jsonPath);
    void process();
private:
    string m_inputPath, m_outputPath;
    bool m_isDisplay = false;
    Image m_img;
    vector<FilterPtr> m_filters;
};

#endif //IMAGE_EDITOR_EDITOR_H
