#pragma once

#include <string>
#include <functional>
#include <map>
#include <utility>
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
    static bool canImplicitlyConvert(
        const std::string& sourceType,
        const std::string& targetType
    );
private:
    using ConversionKey = std::pair<std::string, std::string>;
    using ConversionFunction = std::function<Value(const Value&)>;

    static const std::map<ConversionKey, ConversionFunction> conversions;
    static bool isArithmeticOperator(const std::string& operation);
};