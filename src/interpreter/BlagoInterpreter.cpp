#include "BlagoInterpreter.h"
#include <any>
#include <string>
#include <iostream>

antlrcpp::Any BlagoInterpreter::visitFactor(BlagoParser::FactorContext* ctx) {
    if (ctx->INTEGER_LITERAL()) {
        return std::stoi(ctx->INTEGER_LITERAL()->getText());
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
    int left = std::any_cast<int>(visit(ctx->term()));
    int right = std::any_cast<int>(visit(ctx->factor()));
    if (ctx->MULTIPLY()) {
        return left * right;
    } 
    return left / right;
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

        if (left.type() == typeid(std::string) || right.type() == typeid(std::string)) {
            std::string leftText = left.type() == typeid(std::string)
                ? std::any_cast<std::string>(left)
                : std::to_string(std::any_cast<int>(left));

            std::string rightText = right.type() == typeid(std::string)
                ? std::any_cast<std::string>(right)
                : std::to_string(std::any_cast<int>(right));

            return leftText + rightText;
        }
    }

    int leftValue = std::any_cast<int>(left);
    int rightValue = std::any_cast<int>(right);

    return leftValue - rightValue;
}

antlrcpp::Any BlagoInterpreter::visitPrintStatement(BlagoParser::PrintStatementContext* ctx) {
    auto result = visit(ctx->expression());

    if (result.type() == typeid(int)) {
        std::cout << std::any_cast<int>(result) << '\n';
    } else if (result.type() == typeid(std::string)) {
        std::cout << std::any_cast<std::string>(result) << '\n';
    }

    return nullptr;
}