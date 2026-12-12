#include "BlagoInterpreter.h"
#include <any>
#include <string>
#include <iostream>

antlrcpp::Any BlagoInterpreter::visitFactor(BlagoParser::FactorContext* ctx) {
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

antlrcpp::Any BlagoInterpreter::visitExpression(BlagoParser::ExpressionContext* ctx) {
    if (ctx->expression() == nullptr) {
        return visit(ctx->term());
    }

    auto left = visit(ctx->expression());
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