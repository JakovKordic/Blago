#pragma once

#include <string>
#include "types/Variable.h"

class TypeSystem {
public:
    static std::string getValueType(const Value& value);
    static bool isValidType(const std::string& type);
    static Value convertValue(const std::string& targetType, const Value& value);
    static std::string getArithmeticResultType(
        const std::string& operation,
        const std::string& leftType,
        const std::string& rightType
    );
};