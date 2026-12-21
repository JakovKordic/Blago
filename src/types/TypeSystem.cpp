#include "TypeSystem.h"
#include <stdexcept>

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

    if (sourceType == "char" && targetType == "int") {
        return static_cast<int>(std::get<char>(value));
    }

    if (sourceType == "char" && targetType == "float") {
        return static_cast<float>(static_cast<int>(std::get<char>(value)));
    }

    throw std::runtime_error(
        "Invalid conversion from '" + sourceType + "' to '" + targetType + "'"
    );
}

std::string TypeSystem::getArithmeticResultType(
    const std::string& operation,
    const std::string& leftType,
    const std::string& rightType
) {
    if (leftType == rightType) {
        if (leftType == "int" || leftType == "float") {
            if (operation == "+" || operation == "-" ||
                operation == "*" || operation == "/") {
                return leftType;
            }

            if (operation == "%" && leftType == "int") {
                return "int";
            }
        }
    }

    if (
        (leftType == "int" && rightType == "float") ||
        (leftType == "float" && rightType == "int")
    ) {
        throw std::runtime_error(
            "Implicit conversion from 'int' to 'float' is not allowed."
        );
    }

    throw std::runtime_error(
        "Operator '" + operation + "' cannot be applied to '" +
        leftType + "' and '" + rightType + "'."
    );
}