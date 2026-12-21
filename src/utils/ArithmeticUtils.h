#pragma once

#include <cmath>
#include <stdexcept>

class ArithmeticUtils {
public:
    template <typename T>
    static T checkedMultiplyIntegral(T left, T right) {
        T result;

        if (__builtin_mul_overflow(left, right, &result)) {
            throw std::runtime_error("Integer overflow in multiplication operation");
        }

        return result;
    }

    template <typename T>
    static T checkedMultiplyFloatingPoint(T left, T right) {
        T result = left * right;

        if (std::isfinite(left) && std::isfinite(right) && !std::isfinite(result)) {
            throw std::runtime_error("Floating-point overflow in multiplication operation");
        }

        return result;
    }
};