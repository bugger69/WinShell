#include <map>
#include <string>

std::map<char, int> preced = {
    {'^', 3},
    {'/', 2},
    {'*', 2},
    {'+', 1},
    {'-', 1},
    {'(', 0},
    {')', 0}
};