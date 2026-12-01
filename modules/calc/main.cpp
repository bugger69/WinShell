#include <iostream>
#include <vector>
#include <string>

int seperateArgs(std::vector<std::string> &args) {

    return 0;
}

std::vector<std::string> convertToPostfix(std::vector<std::string> &args) {
    return {};
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc), expr;
    int ret = 0;

    if(args.size() == 1) ret = seperateArgs(args);
    if(ret == 0) expr = convertToPostfix(args);
    return ret;
}