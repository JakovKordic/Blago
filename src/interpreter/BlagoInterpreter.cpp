#include "BlagoInterpreter.h"
#include <any>

antlrcpp::Any BlagoInterpreter::visitFactor(BlagoParser::FactorContext* ctx) {
    if (ctx->INTEGER_LITERAL()) {
        return std::stoi(ctx->INTEGER_LITERAL()->getText());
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
    int left = std::any_cast<int>(visit(ctx->expression()));
    int right = std::any_cast<int>(visit(ctx->term()));
    if (ctx->PLUS()) {
        return left + right;
    } 
    return left - right;
}