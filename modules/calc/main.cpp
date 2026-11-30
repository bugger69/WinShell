#include <iostream>
#include <vector>
#include <string>

std::vector<std::string> convertToPostfix(std::vector<std::string> &args) {
    return {};
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc), expr;

    expr = convertToPostfix(args);
    return 0;
}