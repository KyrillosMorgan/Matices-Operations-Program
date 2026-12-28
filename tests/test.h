/*
Add these lines to your code to use test inputs:
#include "tests/test.h"
#define INPUTPATH "tests/input.txt"
*/

#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#define getline(cin,input) nextLine(input)
#ifndef INPUTPATH
#define INPUTPATH "tests/input.txt"
#endif

int currentLine=-1;
std::vector<std::string> lines;
void fetchTestInput() {
    std::ifstream file(INPUTPATH);
    if (!file) {
        throw std::runtime_error("Could not open input.txt");
    }
    std::string text((std::istreambuf_iterator<char>(file)),
                    std::istreambuf_iterator<char>());
    size_t pos = 0;
    while ((pos = text.find('\n')) != std::string::npos) {
        lines.push_back(text.substr(0, pos));
        text.erase(0, pos + 1);
    }
    if (!text.empty()) {
        lines.push_back(text);
    }
}
bool nextLine(std::string &in) {
    if (currentLine==-1) {
        fetchTestInput();
    }
    currentLine++;
    if (currentLine>=lines.size()) {
        std::string newInput;
        #undef getline
        bool hasNewInput = static_cast<bool>(getline(cin,newInput));
        #define getline(cin,input) nextLine(input)
        if (!hasNewInput) {
            return false;
        }
        lines.push_back(newInput);
    }
    std::cout << lines[currentLine] << std::endl;
    in=lines[currentLine];
    return true;
}

