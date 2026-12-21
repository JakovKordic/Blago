#pragma once

#include <string>
#include <variant>

struct Uninitialized {};

using Value = std::variant<Uninitialized, int, float, bool, char, std::string>;

struct Variable {
    std::string type;
    Value value;
};