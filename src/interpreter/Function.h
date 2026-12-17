#pragma once

#include <string>
#include <vector>
#include "BlagoParser.h"

struct Parameter {
    std::string type;
    std::string name;
};

struct Function {
    std::string returnType;
    std::string name;
    std::vector<Parameter> parameters;
    BlagoParser::BlockContext* body;
};