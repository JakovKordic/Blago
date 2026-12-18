#pragma once

#include <string>
#include <variant>

using Value = std::variant<int, float, bool, char, std::string>;

struct Variable {
    std::string type;
    Value value;
};