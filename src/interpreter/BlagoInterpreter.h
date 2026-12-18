#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <optional>
#include "Variable.h"
#include "Function.h"
#include "BlagoBaseVisitor.h"

class BlagoInterpreter : public BlagoBaseVisitor {
private:
    std::unordered_map<std::string,std::vector<Function>> functions;
    std::vector<std::unordered_map<std::string, Variable>> scopes{
        std::unordered_map<std::string, Variable>{}
    };
    std::string getValueType(const Value& value);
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
    antlrcpp::Any visitWhileStatement(BlagoParser::WhileStatementContext* ctx) override;
    antlrcpp::Any visitForStatement(BlagoParser::ForStatementContext* ctx) override;
    antlrcpp::Any visitBreakStatement(BlagoParser::BreakStatementContext* ctx) override;
    antlrcpp::Any visitContinueStatement(BlagoParser::ContinueStatementContext* ctx) override;
    antlrcpp::Any visitVariableDeclaration(BlagoParser::VariableDeclarationContext* ctx) override;
    antlrcpp::Any visitAssignment(BlagoParser::AssignmentContext* ctx) override;
    antlrcpp::Any visitVariable(BlagoParser::VariableContext* ctx) override;
    antlrcpp::Any visitProgram(BlagoParser::ProgramContext* ctx) override;
    antlrcpp::Any visitFunctionCall(BlagoParser::FunctionCallContext* ctx) override;
    antlrcpp::Any visitReturnStatement(BlagoParser::ReturnStatementContext* ctx) override;
    void loadFunctions(BlagoParser::ProgramContext* ctx);
    void declareVariable(const std::string& name, const std::string& type, const std::optional<antlrcpp::Any>& value);
    void assignVariable(const std::string& name, const antlrcpp::Any& result);
    void enterScope();
    void exitScope();
};

class BreakException {};
class ContinueException {};
class ReturnException {
public:
    std::optional<Value> value;
};