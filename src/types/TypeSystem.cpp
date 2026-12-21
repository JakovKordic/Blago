#include "TypeSystem.h"
#include <stdexcept>

const std::map<TypeSystem::ConversionKey, TypeSystem::ConversionFunction>
    TypeSystem::conversions = {
        {
            {"bool", "int"},
            [](const Value& value) -> Value {
                return static_cast<int>(std::get<bool>(value));
            }
        },
        {
            {"bool", "float"},
            [](const Value& value) -> Value {
                return static_cast<float>(std::get<bool>(value));
            }
        },
        {
            {"bool", "char"},
            [](const Value& value) -> Value {
                return static_cast<char>(std::get<bool>(value) ? 1 : 0);
            }
        },
        {
            {"char", "int"},
            [](const Value& value) -> Value {
                return static_cast<int>(std::get<char>(value));
            }
        },
        {
            {"char", "float"},
            [](const Value& value) -> Value {
                return static_cast<float>(
                    static_cast<int>(std::get<char>(value))
                );
            }
        }
    };

std::string TypeSystem::getValueType(const Value& value) {
    if (std::holds_alternative<int>(value)) return "int";
    if (std::holds_alternative<float>(value)) return "float";
    if (std::holds_alternative<bool>(value)) return "bool";
    if (std::holds_alternative<char>(value)) return "char";
    if (std::holds_alternative<std::string>(value)) return "string";

    throw std::runtime_error("Unsupported value type");
}

bool TypeSystem::isValidType(const std::string& type) {
    return type == "int" ||
           type == "float" ||
           type == "bool" ||
           type == "char" ||
           type == "string";
}

Value TypeSystem::convertValue(const std::string& targetType, const Value& value) {
    if (!isValidType(targetType)) {
        throw std::runtime_error("Unknown type '" + targetType + "'");
    }

    const std::string sourceType = getValueType(value);

    if (sourceType == targetType) {
        return value;
    }

    auto key = std::make_pair(sourceType, targetType);

    auto it = conversions.find(key);

    if(it != conversions.end()){
        return it->second(value);
    }

    throw std::runtime_error(
        "Invalid conversion from '" + sourceType + "' to '" + targetType + "'"
    );
}

bool TypeSystem::canImplicitlyConvert(const std::string& sourceType, const std::string& targetType){
    if(sourceType == targetType){
        return true;
    }
    auto key = std::make_pair(sourceType, targetType);
    
    auto it = conversions.find(key);
    
    return it != conversions.end();
}

bool TypeSystem::isArithmeticOperator(const std::string& operation) {
    return operation == "+" ||
           operation == "-" ||
           operation == "*" ||
           operation == "/" ||
           operation == "%";
}

std::string TypeSystem::getArithmeticResultType(
    const std::string& operation,
    const std::string& leftType,
    const std::string& rightType
) {
    if(!isArithmeticOperator(operation)){
        throw std::runtime_error(
            "Unknown operator '" + operation + "'"
        );
    }

    for (const std::string& candidate : {"int", "float"}) {
        if (
            canImplicitlyConvert(leftType, candidate) &&
            canImplicitlyConvert(rightType, candidate)
        ) {
            return candidate;
        }
    }

    throw std::runtime_error(
        "Operator '" + operation + "' cannot be applied to '" +
        leftType + "' and '" + rightType + "'."
    );
}