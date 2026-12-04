#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include "context.hpp"

/* Debugging functions */
int printPostfix(std::vector<std::string> &args) {
    for(auto it : args) {
        std::cout << it;
    }
    std::cout << std::endl;
    return 0;
}

/* Conversion Helpers */
int getInt(std::string str) {
    int number = 0;
    try {
        number = std::stoi(str);
    } catch (const std::invalid_argument&) {
        return -1;
    } catch (const std::out_of_range&) {
        return -2;
    }
    return number;
}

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
    std::vector<char> stk;
    std::vector<std::string> post;
    for(auto it : args) {
        if(it.empty()) continue;
        if(it.size() > 1 || preced.find(it[0]) == preced.end()) {
            post.push_back(it);
        } else {
            while (!stk.empty() && preced[stk.front()] <= preced[it[0]]) {
                std::string str;
                str.push_back(stk.front());
                post.push_back(str);
                stk.pop_back();
            }
            stk.push_back(it[0]);
        }
    }
    while(!stk.empty()) {
        std::string str;
        str.push_back(stk.front());
        post.push_back(str);
        stk.pop_back();
    }
    return post;
}

int solvePostfix(std::vector<std::string> &expr) {
    int ret = 0;
    std::vector<int> valstk;
    std::vector<char> stk;
    for(auto it : expr) {
        if(it.size() == 1 && preced.find(it[0]) != preced.end()) {

        } else {
            int num = getInt(it);
            if(num < 0) {
                ret = -1;
                break;
            }
        }
    }
    return ret;
}

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc), expr;
    int ret = 0, out = 0;

    if(args.size() == 1) ret = seperateArgs(args);
    if(ret == 0) expr = convertToPostfix(args);
    printPostfix(expr);
    if (ret == 0) out = solvePostfix(expr);
    if(ret == 0) std::cout << out << std::endl;
    return ret;
}