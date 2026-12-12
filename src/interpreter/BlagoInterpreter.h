#pragma once

#include "BlagoBaseVisitor.h"

class BlagoInterpreter : public BlagoBaseVisitor {
public:
    antlrcpp::Any visitFactor(BlagoParser::FactorContext* ctx) override;
    antlrcpp::Any visitTerm(BlagoParser::TermContext* ctx) override;
    antlrcpp::Any visitExpression(BlagoParser::ExpressionContext* ctx) override;
    antlrcpp::Any visitArithmeticExpression(BlagoParser::ArithmeticExpressionContext* ctx) override;
    antlrcpp::Any visitLogicalAnd(BlagoParser::LogicalAndContext* ctx) override;
    antlrcpp::Any visitLogicalOr(BlagoParser::LogicalOrContext* ctx) override;
    antlrcpp::Any visitPrintStatement(BlagoParser::PrintStatementContext* ctx) override;
    antlrcpp::Any visitComparisonExpression(BlagoParser::ComparisonExpressionContext* ctx) override;
    antlrcpp::Any visitIfStatement(BlagoParser::IfStatementContext* ctx) override;
};