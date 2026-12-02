#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "context.hpp"

int seperateArgs(std::vector<std::string> &args) {
    std::vector<std::string> finalargs;
    std::stringstream str(args[0]);
    std::string ch;
    while(getline(str, ch, ' ')) {
        finalargs.push_back(ch);
    }
    args = finalargs;
    return 0;
}

std::vector<std::string> convertToPostfix(std::vector<std::string> &args) {
    std::vector<std::string> stk;
    return {};
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc), expr;
    int ret = 0;

    if(args.size() == 1) ret = seperateArgs(args);
    if(ret == 0) expr = convertToPostfix(args);
    return ret;
}