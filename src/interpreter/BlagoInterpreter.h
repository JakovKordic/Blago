#pragma once

#include "BlagoBaseVisitor.h"
#include <any>

class BlagoInterpreter : public BlagoBaseVisitor {
public:
    antlrcpp::Any visitFactor(BlagoParser::FactorContext *ctx) override;
    antlrcpp::Any visitTerm(BlagoParser::TermContext *ctx) override;
    antlrcpp::Any visitExpression(BlagoParser::ExpressionContext *ctx) override;
    antlrcpp::Any visitPrintStatement(BlagoParser::PrintStatementContext *ctx) override {
        int result = std::any_cast<int>(visit(ctx->expression()));
        std::cout << result << '\n';
        return nullptr;
    }
};