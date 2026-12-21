#include "types/TypeSystem.h"

#include <exception>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const std::string& description) {
    if (!condition) {
        ++failures;
        std::cerr << "FAILED: " << description << '\n';
    }
}

void checkType(
    const std::string& actual,
    const std::string& expected,
    const std::string& description
) {
    check(
        actual == expected,
        description + ": expected '" + expected + "', got '" + actual + "'"
    );
}

// Compares both the stored type and the stored value.
template <typename T>
void checkValue(const Value& actual, const T& expected, const std::string& description) {
    const T* value = std::get_if<T>(&actual);

    check(value != nullptr, description + ": wrong result type");
    if (value != nullptr) {
        check(*value == expected, description + ": wrong result value");
    }
}

void checkError(
    const std::function<void()>& action,
    const std::string& expectedMessage,
    const std::string& description
) {
    try {
        action();
    } catch (const std::runtime_error& error) {
        check(
            error.what() == expectedMessage,
            description + ": expected error \"" + expectedMessage +
                "\", got \"" + error.what() + "\""
        );
        return;
    }

    check(false, description + ": expected an error, but none was thrown");
}

const std::vector<std::string> allTypes = {"int", "float", "bool", "char", "string"};

// Every implicit conversion between two different types that BLAGO allows.
const std::set<std::pair<std::string, std::string>> allowedConversions = {
    {"bool", "int"},
    {"bool", "float"},
    {"bool", "char"},
    {"char", "int"},
    {"char", "float"},
};

bool isAllowed(const std::string& source, const std::string& target) {
    return source == target || allowedConversions.count({source, target}) > 0;
}

void testValueTypes() {
    checkType(TypeSystem::getValueType(Value(42)), "int", "type of int value");
    checkType(TypeSystem::getValueType(Value(2.5f)), "float", "type of float value");
    checkType(TypeSystem::getValueType(Value(true)), "bool", "type of bool value");
    checkType(TypeSystem::getValueType(Value('a')), "char", "type of char value");
    checkType(
        TypeSystem::getValueType(Value(std::string("text"))), "string", "type of string value"
    );

    checkError(
        [] { TypeSystem::getValueType(Value(Uninitialized{})); },
        "Unsupported value type",
        "type of uninitialized value"
    );

    for (const auto& type : allTypes) {
        check(TypeSystem::isValidType(type), "'" + type + "' should be a valid type");
    }

    for (const std::string type : {"", "void", "double", "Int", "INT", " int", "int "}) {
        check(!TypeSystem::isValidType(type), "'" + type + "' should not be a valid type");
    }
}

void testConvertValue() {
    // Same type: the value is unchanged.
    checkValue(TypeSystem::convertValue("int", Value(-42)), -42, "int -> int");
    checkValue(TypeSystem::convertValue("float", Value(2.5f)), 2.5f, "float -> float");
    checkValue(TypeSystem::convertValue("bool", Value(true)), true, "bool -> bool");
    checkValue(TypeSystem::convertValue("char", Value('a')), 'a', "char -> char");
    checkValue(
        TypeSystem::convertValue("string", Value(std::string("text"))),
        std::string("text"),
        "string -> string"
    );

    checkValue(TypeSystem::convertValue("int", Value(true)), 1, "true -> int");
    checkValue(TypeSystem::convertValue("int", Value(false)), 0, "false -> int");
    checkValue(TypeSystem::convertValue("float", Value(true)), 1.0f, "true -> float");
    checkValue(TypeSystem::convertValue("float", Value(false)), 0.0f, "false -> float");

    // bool -> char gives code points 1 and 0, not '1' and '0'.
    checkValue(TypeSystem::convertValue("char", Value(true)), '\x01', "true -> char");
    checkValue(TypeSystem::convertValue("char", Value(false)), '\0', "false -> char");

    checkValue(TypeSystem::convertValue("int", Value('A')), 65, "'A' -> int");
    checkValue(TypeSystem::convertValue("int", Value('0')), 48, "'0' -> int");
    checkValue(TypeSystem::convertValue("int", Value('\0')), 0, "'\\0' -> int");
    checkValue(TypeSystem::convertValue("float", Value('A')), 65.0f, "'A' -> float");

    // Every conversion that is not allowed must fail.
    const std::map<std::string, Value> samples = {
        {"int", Value(1)},
        {"float", Value(1.0f)},
        {"bool", Value(true)},
        {"char", Value('a')},
        {"string", Value(std::string("1"))},
    };

    for (const auto& sample : samples) {
        const std::string& source = sample.first;
        const Value& value = sample.second;

        for (const auto& target : allTypes) {
            if (isAllowed(source, target)) {
                continue;
            }

            checkError(
                [&] { TypeSystem::convertValue(target, value); },
                "Invalid conversion from '" + source + "' to '" + target + "'",
                source + " -> " + target
            );
        }
    }

    checkError(
        [] { TypeSystem::convertValue("double", Value(1)); },
        "Unknown type 'double'",
        "int -> unknown type"
    );
    checkError(
        [] { TypeSystem::convertValue("int", Value(Uninitialized{})); },
        "Unsupported value type",
        "uninitialized -> int"
    );
}

void testCanImplicitlyConvert() {
    for (const auto& source : allTypes) {
        for (const auto& target : allTypes) {
            const bool expected = isAllowed(source, target);

            check(
                TypeSystem::canImplicitlyConvert(source, target) == expected,
                source + " -> " + target + " should " + (expected ? "" : "not ") + "be allowed"
            );
        }

        check(
            !TypeSystem::canImplicitlyConvert(source, "double"),
            source + " -> unknown type should not be allowed"
        );
        check(
            !TypeSystem::canImplicitlyConvert("double", source),
            "unknown type -> " + source + " should not be allowed"
        );
    }
}

void checkArithmetic(
    const std::string& operation,
    const std::string& left,
    const std::string& right,
    const std::string& expected
) {
    const std::string description = left + " " + operation + " " + right;

    try {
        checkType(
            TypeSystem::getArithmeticResultType(operation, left, right), expected, description
        );
    } catch (const std::exception& error) {
        check(false, description + ": unexpected error \"" + error.what() + "\"");
    }
}

void checkArithmeticError(
    const std::string& operation,
    const std::string& left,
    const std::string& right
) {
    checkError(
        [&] { TypeSystem::getArithmeticResultType(operation, left, right); },
        "Operator '" + operation + "' cannot be applied to '" + left + "' and '" + right + "'.",
        left + " " + operation + " " + right
    );
}

void testArithmeticResultType() {
    const std::vector<std::string> intCompatible = {"int", "bool", "char"};

    for (const std::string operation : {"+", "-", "*", "/", "%"}) {
        // Operands that all convert to int produce int, including int / int.
        for (const auto& left : intCompatible) {
            for (const auto& right : intCompatible) {
                checkArithmetic(operation, left, right, "int");
            }
        }

        // int -> float may lose information, so these cannot be mixed.
        checkArithmeticError(operation, "int", "float");
        checkArithmeticError(operation, "float", "int");

        for (const auto& type : allTypes) {
            checkArithmeticError(operation, "string", type);
            checkArithmeticError(operation, type, "string");
        }

        checkArithmeticError(operation, "double", "int");
        checkArithmeticError(operation, "int", "double");

        // Includes float % float, which follows Rust semantics.
        checkArithmetic(operation, "float", "float", "float");

        for (const std::string type : {"bool", "char"}) {
            checkArithmetic(operation, "float", type, "float");
            checkArithmetic(operation, type, "float", "float");
        }
    }

    for (const std::string operation : {"", "^", "==", "&&", "++"}) {
        checkError(
            [&] { TypeSystem::getArithmeticResultType(operation, "int", "int"); },
            "Unknown operator '" + operation + "'",
            "operator '" + operation + "'"
        );
    }
}

} // namespace

// Runs the test group named by the only argument, so CTest reports each separately.
int main(int argc, char* argv[]) {
    const std::map<std::string, std::function<void()>> groups = {
        {"value_types", testValueTypes},
        {"convert_value", testConvertValue},
        {"can_implicitly_convert", testCanImplicitlyConvert},
        {"arithmetic_result_type", testArithmeticResultType},
    };

    const auto group = argc == 2 ? groups.find(argv[1]) : groups.end();

    if (group == groups.end()) {
        std::cerr << "Usage: type_system_tests <group>\nGroups:\n";
        for (const auto& entry : groups) {
            std::cerr << "  " << entry.first << '\n';
        }
        return 2;
    }

    try {
        group->second();
    } catch (const std::exception& error) {
        check(false, std::string("unexpected error: ") + error.what());
    }

    return failures == 0 ? 0 : 1;
}
