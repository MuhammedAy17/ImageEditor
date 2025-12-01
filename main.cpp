#include <iostream>
#include "Editor.h"

int main(int argc, char* argv[]) {
    if (argc != 3 || string(argv[1]) != "--config") {
        cerr << "Error : Invalid Configuration Usage=" << endl;
        return 1;
    }
    try {
        Editor editor;
        editor.loadJson(argv[2]);
        editor.process();
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }
    return 0;
}
