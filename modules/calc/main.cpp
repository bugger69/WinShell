#include <iostream>
#include <sstream>
#include <vector>
#include <string>
#include <math.h>
#include "context.hpp"

/* Debugging functions */
int printPostfix(std::vector<std::string> &args) {
    for(auto it : args) {
        std::cout << it << " ";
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
        if(it == "(") {
            stk.push_back(it[0]);
        } else if (it == ")") {
            while(stk.back() != '(') {
                post.push_back(std::string(1, stk.back()));
                stk.pop_back();
            }
            stk.pop_back();
        } else if(it.size() > 1 || preced.find(it[0]) == preced.end()) {
            post.push_back(it);
        } else {
            while (!stk.empty() && preced[stk.back()] >= preced[it[0]]) {
                std::string str;
                str.push_back(stk.back());
                post.push_back(str);
                stk.pop_back();
            }
            stk.push_back(it[0]);
        }
    }
    while(!stk.empty()) {
        std::string str;
        str.push_back(stk.back());
        post.push_back(str);
        stk.pop_back();
    }
    return post;
}

/* Solving the expression */
int solveExpr(int u1, int u2, char o) {
    switch(o) {
        case '+': {
            return u1 + u2;
        }
        case '-': {
            return u1 - u2;
        }
        case '*': {
            return u1 * u2;
        }
        case '/': {
            return u1 / u2;
        }
        case '^': {
            return pow(u1, u2);
        }
        default: throw std::invalid_argument("Unknown operator");
    };

        
}

int solvePostfix(std::vector<std::string> &expr) {
    int ret = 0;
    std::vector<int> valstk;
    for(auto it : expr) {
        if(it.size() == 1 && preced.find(it[0]) != preced.end()) {
            int v1 = valstk[valstk.size() - 1];
            valstk.erase(valstk.begin() + valstk.size() - 1);
            int v2 = valstk[valstk.size() - 1];
            valstk.erase(valstk.begin() + valstk.size() - 1);
            int val = solveExpr(v1, v2, it[0]);
            valstk.push_back(val);
        } else {
            int num = getInt(it);
            if(num < 0) {
                ret = -1;
                break;
            }
            valstk.push_back(num);
        }
    }
    ret = valstk[valstk.size() - 1];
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