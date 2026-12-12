#include "BlagoInterpreter.h"
#include <stdexcept>
#include <any>
#include <string>
#include <iostream>

antlrcpp::Any BlagoInterpreter::visitFactor(BlagoParser::FactorContext* ctx) {
    if (ctx->NOT()) {
        auto value = visit(ctx->factor());
        return !std::any_cast<bool>(value);
    }

    if (ctx->INTEGER_LITERAL()) {
        return std::stoi(ctx->INTEGER_LITERAL()->getText());
    } 

    if (ctx->FLOAT_LITERAL()) {
        return std::stof(ctx->FLOAT_LITERAL()->getText());
    }

    if (ctx->BOOLEAN_LITERAL()) {
        std::string value = ctx->BOOLEAN_LITERAL()->getText();
        return value == "true";
    }

    if (ctx->STRING_LITERAL()) {
        std::string value = ctx->STRING_LITERAL()->getText();
        return value.substr(1, value.length() - 2);
    }

    return visit(ctx->expression());
}

antlrcpp::Any BlagoInterpreter::visitTerm(BlagoParser::TermContext* ctx) {
    if (ctx->term() == nullptr) {
        return visit(ctx->factor());
    } 

    auto left = visit(ctx->term());
    auto right = visit(ctx->factor());
    
    if (left.type() == typeid(int) && right.type() == typeid(int)) {
        int leftValue = std::any_cast<int>(left);
        int rightValue = std::any_cast<int>(right);

        if (ctx->MULTIPLY()) {
            return leftValue * rightValue;
        } 
        return leftValue / rightValue;
    }

    float leftValue = left.type() == typeid(int)
        ? std::any_cast<int>(left)
        : std::any_cast<float>(left);
    float rightValue = right.type() == typeid(int)
        ? std::any_cast<int>(right)
        : std::any_cast<float>(right);
    
    if (ctx->MULTIPLY()) {
        return leftValue * rightValue;
    }

    return leftValue / rightValue;
}

antlrcpp::Any BlagoInterpreter::visitArithmeticExpression(BlagoParser::ArithmeticExpressionContext* ctx) {
    if (ctx->arithmeticExpression() == nullptr) {
        return visit(ctx->term());
    }

    auto left = visit(ctx->arithmeticExpression());
    auto right = visit(ctx->term());

    if (ctx->PLUS()) {
        if (left.type() == typeid(int) && right.type() == typeid(int)) {
            return std::any_cast<int>(left) + std::any_cast<int>(right);
        }

        if (left.type() == typeid(float) || right.type() == typeid(float)) {
            if (left.type() != typeid(std::string) && right.type() != typeid(std::string)) {
                float leftValue = left.type() == typeid(int)
                    ? static_cast<float>(std::any_cast<int>(left))
                    : std::any_cast<float>(left);

                float rightValue = right.type() == typeid(int)
                    ? static_cast<float>(std::any_cast<int>(right))
                    : std::any_cast<float>(right);

                return leftValue + rightValue;
            }
        }

        std::string leftText = left.type() == typeid(std::string)
            ? std::any_cast<std::string>(left)
            : left.type() == typeid(bool)
                ? (std::any_cast<bool>(left) ? "true" : "false")
                : left.type() == typeid(float)
                    ? std::to_string(std::any_cast<float>(left))
                    : std::to_string(std::any_cast<int>(left));
        std::string rightText = right.type() == typeid(std::string)
            ? std::any_cast<std::string>(right)
            : right.type() == typeid(bool)
                ? (std::any_cast<bool>(right) ? "true" : "false")
                : right.type() == typeid(float)
                    ? std::to_string(std::any_cast<float>(right))
                    : std::to_string(std::any_cast<int>(right));

            return leftText + rightText;
        }

    if (left.type() == typeid(int) && right.type() == typeid(int)) {
        int leftValue = std::any_cast<int>(left);
        int rightValue = std::any_cast<int>(right);

        return leftValue - rightValue;
    }

    float leftValue = left.type() == typeid(int)
        ? static_cast<float>(std::any_cast<int>(left))
        : std::any_cast<float>(left);

    float rightValue = right.type() == typeid(int)
        ? static_cast<float>(std::any_cast<int>(right))
        : std::any_cast<float>(right);

    return leftValue - rightValue;
}

antlrcpp::Any BlagoInterpreter::visitComparisonExpression(BlagoParser::ComparisonExpressionContext* ctx) {
    auto left = visit(ctx->arithmeticExpression(0));

    if (ctx->arithmeticExpression().size() == 1) {
        return left;
    }

    auto right = visit(ctx->arithmeticExpression(1));

    if (
        (left.type() == typeid(int) || left.type() == typeid(float)) &&
        (right.type() == typeid(int) || right.type() == typeid(float))
    ) {
        float leftValue = left.type() == typeid(int)
            ? static_cast<float>(std::any_cast<int>(left))
            : std::any_cast<float>(left);

        float rightValue = right.type() == typeid(int)
            ? static_cast<float>(std::any_cast<int>(right))
            : std::any_cast<float>(right);

        if (ctx->GREATER()) return leftValue > rightValue;
        if (ctx->LESS()) return leftValue < rightValue;
        if (ctx->GREATER_EQUAL()) return leftValue >= rightValue;
        if (ctx->LESS_EQUAL()) return leftValue <= rightValue;
        if (ctx->EQUAL()) return leftValue == rightValue;
        if (ctx->NOT_EQUAL()) return leftValue != rightValue;
    }

    if (left.type() == typeid(std::string) && right.type() == typeid(std::string)) {
        std::string leftValue = std::any_cast<std::string>(left);
        std::string rightValue = std::any_cast<std::string>(right);

        if (ctx->EQUAL()) return leftValue == rightValue;
        if (ctx->NOT_EQUAL()) return leftValue != rightValue;
    }

    if (left.type() == typeid(bool) && right.type() == typeid(bool)) {
        bool leftValue = std::any_cast<bool>(left);
        bool rightValue = std::any_cast<bool>(right);

        if (ctx->EQUAL()) return leftValue == rightValue;
        if (ctx->NOT_EQUAL()) return leftValue != rightValue;
    }

    throw std::runtime_error("Invalid comparison between values");
}

antlrcpp::Any BlagoInterpreter::visitLogicalAnd(BlagoParser::LogicalAndContext* ctx) {
    if (ctx->logicalAnd() == nullptr) {
        return visit(ctx->comparisonExpression());
    }

    auto left = visit(ctx->logicalAnd());
    bool leftValue = std::any_cast<bool>(left);

    if (!leftValue) {
        return false;
    }

    auto right = visit(ctx->comparisonExpression());
    return std::any_cast<bool>(right);
}

antlrcpp::Any BlagoInterpreter::visitLogicalOr(BlagoParser::LogicalOrContext* ctx) {
    if (ctx->logicalOr() == nullptr) {
        return visit(ctx->logicalAnd());
    }

    auto left = visit(ctx->logicalOr());
    bool leftValue = std::any_cast<bool>(left);

    if (leftValue) {
        return true;
    }

    auto right = visit(ctx->logicalAnd());
    return std::any_cast<bool>(right);
}

antlrcpp::Any BlagoInterpreter::visitPrintStatement(BlagoParser::PrintStatementContext* ctx) {
    auto result = visit(ctx->expression());

    if (result.type() == typeid(int)) {
        std::cout << std::any_cast<int>(result) << '\n';
    } else if (result.type() == typeid(float)) {
        std::cout << std::any_cast<float>(result) << '\n';
    } else if (result.type() == typeid(bool)) {
        std::cout << (std::any_cast<bool>(result) ? "true" : "false") << '\n';
    } else if (result.type() == typeid(std::string)) {
        std::cout << std::any_cast<std::string>(result) << '\n';
    }

    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitIfStatement(BlagoParser::IfStatementContext* ctx) {
    for (size_t i = 0; i < ctx->expression().size(); i++) {
        auto condition = visit(ctx->expression(i));

        if (condition.type() != typeid(bool)) {
            throw std::runtime_error("If condition must be a boolean value");
        }

        if (std::any_cast<bool>(condition)) {
            return visit(ctx->block(i));
        }
    }
    if (ctx->block().size() > ctx->expression().size()) {
        return visit(ctx->block(ctx->block().size() - 1));
    }

    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitExpression(BlagoParser::ExpressionContext* ctx) {
    return visit(ctx->logicalOr());
}