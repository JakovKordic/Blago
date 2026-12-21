#include <stdexcept>
#include <exception>
#include <any>
#include <string>
#include <iostream>
#include <limits>
#include <sstream>
#include <cmath>
#include "utils/ArithmeticUtils.h"
#include "BlagoInterpreter.h"

void BlagoInterpreter::loadFunctions(BlagoParser::ProgramContext* ctx) {
    for (auto function : ctx->functionDeclaration()) {
        Function newFunction;

        newFunction.returnType = function->returnType()
            ? function->returnType()->getText()
            : "void";

        newFunction.name = function->IDENTIFIER()->getText();
        newFunction.body = function->block();

        if (function->parameterList()) {
            for (auto parameter : function->parameterList()->parameter()) {
                newFunction.parameters.push_back({
                    parameter->type()->getText(),
                    parameter->IDENTIFIER()->getText()
                });
            }
        }
        auto existingFunctions = functions.find(newFunction.name);

        if (existingFunctions != functions.end()) {
            for (const auto& existingFunction : existingFunctions->second) {
                if (existingFunction.parameters.size() != newFunction.parameters.size()) {
                    continue;
                }

                bool sameSignature = true;

                for (size_t i = 0; i < newFunction.parameters.size(); i++) {
                    if (existingFunction.parameters[i].type != newFunction.parameters[i].type) {
                        sameSignature = false;
                        break;
                    }
                }

                if (sameSignature) {
                    throw std::runtime_error(
                        "Function '" + newFunction.name + "' is already defined with the same parameter types"
                    );
                }
            }
        }
        
        functions[newFunction.name].push_back(newFunction);
    }
}

antlrcpp::Any BlagoInterpreter::visitProgram(BlagoParser::ProgramContext* ctx) {
    loadFunctions(ctx);

    for (auto statement : ctx->statement()) {
        visit(statement);
    }

    return nullptr;
}

Value toValue(const antlrcpp::Any& value) {
    if (value.type() == typeid(int)) return std::any_cast<int>(value);
    if (value.type() == typeid(float)) return std::any_cast<float>(value);
    if (value.type() == typeid(bool)) return std::any_cast<bool>(value);
    if (value.type() == typeid(char)) return std::any_cast<char>(value);
    if (value.type() == typeid(std::string)) return std::any_cast<std::string>(value);

    throw std::runtime_error("Unsupported variable value");
}

std::string floatToString(float value) {
    std::ostringstream stream;
    stream << value;
    return stream.str();
}

antlrcpp::Any toAny(const Value& value) {
    return std::visit([](const auto& item) -> antlrcpp::Any {
        return item;
    }, value);
}

void BlagoInterpreter::declareVariable(
    const std::string& name,
    const std::string& type,
    const std::optional<antlrcpp::Any>& result
) {
    auto& currentScope = scopes.back();

    if (currentScope.find(name) != currentScope.end()) {
        throw std::runtime_error("Variable '" + name + "' is already declared");
    }

    if (!TypeSystem::isValidType(type)) {
        throw std::runtime_error("Unknown type '" + type + "'");
    }

    Value value = Uninitialized{};

    if (result.has_value()) {
        value = TypeSystem::convertValue(type, toValue(*result));
    }

    currentScope[name] = {type, value};
}

void BlagoInterpreter::assignVariable(const std::string& name, const antlrcpp::Any& result){
    auto it = scopes.rbegin();

    while (it != scopes.rend() && it->find(name) == it->end()){
        ++it;
    }

    if (it == scopes.rend()){
        throw std::runtime_error("Variable '" + name + "' is not declared");
    }

    auto variable = it->find(name);
    Value value = toValue(result);

    value = TypeSystem::convertValue(variable->second.type, value);

    variable->second.value = value;
}

antlrcpp::Any BlagoInterpreter::visitVariableDeclaration(BlagoParser::VariableDeclarationContext* ctx) {
    std::string name = ctx->IDENTIFIER()->getText();
    std::string type = ctx->type()->getText();
    
    auto result = ctx->expression()
        ? std::optional<antlrcpp::Any>{visit(ctx->expression())}
        : std::nullopt;

    declareVariable(name, type, result);

    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitAssignment(BlagoParser::AssignmentContext* ctx) {
    std::string name = ctx->IDENTIFIER()->getText();
    auto result = visit(ctx->expression());

    assignVariable(name, result);

    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitVariable(BlagoParser::VariableContext* ctx) {
    std::string name = ctx->IDENTIFIER()->getText();

    auto it = scopes.rbegin();

    while (it != scopes.rend() && it->find(name) == it->end()) {
        ++it;
    }

    if (it == scopes.rend()) {
        throw std::runtime_error("Variable '" + name + "' is not declared");
    }

    const auto& variable = it->find(name)->second;

    if (std::holds_alternative<Uninitialized>(variable.value)) {
        throw std::runtime_error("Variable '" + name + "' is not initialized");
    }

    return toAny(variable.value);
}

antlrcpp::Any BlagoInterpreter::visitFunctionCall(BlagoParser::FunctionCallContext* ctx) {
    std::string name = ctx->IDENTIFIER()->getText();

    auto it = functions.find(name);

    if (it == functions.end()) {
        throw std::runtime_error("Function '" + name + "' is not defined");
    }
    
    std::vector<antlrcpp::Any> arguments;

    if (ctx->argumentList()) {
        for (auto argument : ctx->argumentList()->expression()) {
            arguments.push_back(visit(argument));
        }
    }

    Function* selectedFunction = nullptr;

    bool matches;

    for (auto& function : it->second) {
        if (function.parameters.size() != arguments.size()){
            continue;
        }
        matches = true;

        for (size_t i = 0; i < arguments.size(); i++) {
            if (function.parameters[i].type != TypeSystem::getValueType(toValue(arguments[i]))) {
                matches = false;
                break;
            }
        }
        if (matches) {
            selectedFunction = &function;
            break;
        }    
    }
    if (!selectedFunction) {
        throw std::runtime_error("No matching overload for function '" + name + "'");
    }

    enterScope();

    for (size_t i = 0; i < arguments.size(); i++) {
        declareVariable(
            selectedFunction->parameters[i].name,
            selectedFunction->parameters[i].type,
            arguments[i]
        );
    }

    antlrcpp::Any result = nullptr;

    bool returnedValue = false;

    try {
        visit(selectedFunction->body);
    } catch (const ReturnException& returnException) {
        if (selectedFunction->returnType == "void" && returnException.value.has_value()) {
            exitScope();
            throw std::runtime_error("Void function '" + name + "' cannot return a value");
        }

        if (selectedFunction->returnType != "void" && !returnException.value.has_value()) {
            exitScope();
            throw std::runtime_error("Function '" + name + "' must return a value");
        }

        if (returnException.value.has_value()) {
            if (TypeSystem::getValueType(*returnException.value) != selectedFunction->returnType) {
                exitScope();
                throw std::runtime_error("Return type mismatch in function '" + name + "'");
            }

            result = toAny(*returnException.value);

            returnedValue = true;
        }
    } catch (...) {
        exitScope();
        throw;
    }
   
    if (selectedFunction->returnType != "void" && !returnedValue) {
        exitScope();
        throw std::runtime_error("Function '" + name + "' must return a value");
    }

    exitScope();

    return result;
}

antlrcpp::Any BlagoInterpreter::visitFactor(BlagoParser::FactorContext* ctx) {
    if (ctx->NOT()) {
        auto value = visit(ctx->factor());
        return !std::any_cast<bool>(value);
    }

    if (ctx->MINUS() && ctx->factor()->INTEGER_LITERAL()) {
        const std::string literal = ctx->factor()->INTEGER_LITERAL()->getText();
        const long long value = std::stoll(literal);

        if (value == static_cast<long long>(std::numeric_limits<int>::max()) + 1) {
            return std::numeric_limits<int>::min();
        }
    }

    if (ctx->PLUS() || ctx->MINUS()) {
        auto value = visit(ctx->factor());

        if (value.type() == typeid(int)) {
            int number = std::any_cast<int>(value);
            return ctx->MINUS() ? -number : number;
        }

        if (value.type() == typeid(float)) {
            float number = std::any_cast<float>(value);
            return ctx->MINUS() ? -number : number;
        }

        throw std::runtime_error("Unary operators require a numeric value");
    }

    if (ctx->INTEGER_LITERAL()) {
        return std::stoi(ctx->INTEGER_LITERAL()->getText());
    } 

    if (ctx->FLOAT_LITERAL()) {
        return std::stof(ctx->FLOAT_LITERAL()->getText());
    }

    if (ctx->CHAR_LITERAL()) {
        std::string value = ctx->CHAR_LITERAL()->getText();
        char character = value[1];
        
        if (character == '\\') {
            char escapeChar = value[2];
            switch (escapeChar) {
                case 'n': return '\n';
                case 't': return '\t';
                case 'r': return '\r';
                case '\\': return '\\';
                case '\'': return '\'';
                case '"': return '"';
                case '0': return '\0';
                default:
                    throw std::runtime_error("Invalid escape sequence: \\" + std::string(1, escapeChar));
            }
        }

        return character;
    }

    if (ctx->BOOLEAN_LITERAL()) {
        std::string value = ctx->BOOLEAN_LITERAL()->getText();
        return value == "true";
    }

    if (ctx->STRING_LITERAL()) {
        std::string value = ctx->STRING_LITERAL()->getText();
        return value.substr(1, value.length() - 2);
    }

    if (ctx->variable()) {
        return visit(ctx->variable());
    }

    if (ctx->functionCall()) {
        return visit(ctx->functionCall());
    }

    return visit(ctx->expression());
}

antlrcpp::Any BlagoInterpreter::visitTerm(BlagoParser::TermContext* ctx) {
    if (ctx->term() == nullptr) {
        return visit(ctx->factor());
    }

    auto left = visit(ctx->term());
    auto right = visit(ctx->factor());
    
    Value leftValue = toValue(left);
    Value rightValue = toValue(right);

    std::string leftType = TypeSystem::getValueType(leftValue);
    std::string rightType = TypeSystem::getValueType(rightValue);

    std::string resultType = TypeSystem::getArithmeticResultType(
        ctx->MULTIPLY() ? "*" :
        ctx->DIVIDE() ? "/" : "%",
        leftType,
        rightType
    );
    
    leftValue = TypeSystem::convertValue(resultType, leftValue);
    rightValue = TypeSystem::convertValue(resultType, rightValue);

    if (resultType == "int") {
        int left = std::get<int>(leftValue);
        int right = std::get<int>(rightValue);

        if (ctx->MULTIPLY()) {
            return ArithmeticUtils::checkedMultiplyIntegral(left, right);
        }
        if (ctx->DIVIDE()) {
            if (right == 0) {
                throw std::runtime_error("Division by zero in division operation");
            }

            if (
                left == std::numeric_limits<int>::min() &&
                right == -1
            ) {
                throw std::runtime_error("Integer overflow in division operation");
            }

            return left / right;
        }
        if (ctx->MODULO()) {
            if (right == 0) {
                throw std::runtime_error("Division by zero in modulo operation");
            }

            if (
                left == std::numeric_limits<int>::min() &&
                right == -1
            ) {
                throw std::runtime_error("Integer overflow in modulo operation");
            }

            return left % right;
        }
    }
    
    if (resultType == "float") {
        float left = std::get<float>(leftValue);
        float right = std::get<float>(rightValue);

        if (ctx->MULTIPLY()) {
            return ArithmeticUtils::checkedMultiplyFloatingPoint(left, right);
        }

        if (ctx->DIVIDE()) {
            if (right == 0.0f) {
                throw std::runtime_error("Division by zero in division operation");
            }

            return left / right;
        }

        if (ctx->MODULO()) {
            if (right == 0.0f) {
                throw std::runtime_error("Division by zero in modulo operation");
            }

            return std::fmod(left, right);
        }
    }
    throw std::runtime_error("Unsupported arithmetic operation");
}

antlrcpp::Any BlagoInterpreter::visitArithmeticExpression(BlagoParser::ArithmeticExpressionContext* ctx) {
    if (ctx->arithmeticExpression() == nullptr) {
        return visit(ctx->term());
    }

    auto left = visit(ctx->arithmeticExpression());
    auto right = visit(ctx->term());

    Value leftValue = toValue(left);
    Value rightValue = toValue(right);

    std::string leftType = TypeSystem::getValueType(leftValue);
    std::string rightType = TypeSystem::getValueType(rightValue);

    if (ctx->PLUS()) {
        if (leftType != "string" && rightType != "string") {
            std::string resultType = TypeSystem::getArithmeticResultType(
                "+", leftType, rightType
            );

            leftValue = TypeSystem::convertValue(resultType, leftValue);
            rightValue = TypeSystem::convertValue(resultType, rightValue);

            if (resultType == "int") {
                return std::get<int>(leftValue) + std::get<int>(rightValue);
            }

            return std::get<float>(leftValue) + std::get<float>(rightValue);
        }

        std::string leftText = leftType == "string"
            ? std::get<std::string>(leftValue)
            : leftType == "bool"
                ? (std::get<bool>(leftValue) ? "true" : "false")
                : leftType == "char"
                    ? std::string(1, std::get<char>(leftValue))
                    : leftType == "float"
                        ? floatToString(std::get<float>(leftValue))
                        : std::to_string(std::get<int>(leftValue));

        std::string rightText = rightType == "string"
            ? std::get<std::string>(rightValue)
            : rightType == "bool"
                ? (std::get<bool>(rightValue) ? "true" : "false")
                : rightType == "char"
                    ? std::string(1, std::get<char>(rightValue))
                    : rightType == "float"
                        ? floatToString(std::get<float>(rightValue))
                        : std::to_string(std::get<int>(rightValue));

        return leftText + rightText;
    }

    std::string resultType = TypeSystem::getArithmeticResultType(
        "-", leftType, rightType
    );

    leftValue = TypeSystem::convertValue(resultType, leftValue);
    rightValue = TypeSystem::convertValue(resultType, rightValue);

    if (resultType == "int") {
        return std::get<int>(leftValue) - std::get<int>(rightValue);
    }

    return std::get<float>(leftValue) - std::get<float>(rightValue);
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

    if (left.type() == typeid(char) && right.type() == typeid(char)) {
        char leftValue = std::any_cast<char>(left);
        char rightValue = std::any_cast<char>(right);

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
    } else if (result.type() == typeid(char)) {
        std::cout << std::any_cast<char>(result) << '\n';
    } else if (result.type() == typeid(bool)) {
        std::cout << (std::any_cast<bool>(result) ? "true" : "false") << '\n';
    } else if (result.type() == typeid(std::string)) {
        std::cout << std::any_cast<std::string>(result) << '\n';
    }

    return nullptr;
}

void BlagoInterpreter::enterScope() {
    scopes.emplace_back();
}

void BlagoInterpreter::exitScope() {
    if (scopes.size() <= 1) {
        throw std::runtime_error("Cannot exit global scope");
    }

    scopes.pop_back();
}

antlrcpp::Any executeBlock(
    BlagoInterpreter* interpreter,
    BlagoParser::BlockContext* block
) {
    interpreter->enterScope();

    try {
        auto result = interpreter->visit(block);
        interpreter->exitScope();
        return result;
    } catch (...) {
        interpreter->exitScope();
        throw;
    }
}

antlrcpp::Any BlagoInterpreter::visitIfStatement(BlagoParser::IfStatementContext* ctx) {
    for (size_t i = 0; i < ctx->expression().size(); i++) {
        auto condition = visit(ctx->expression(i));

        if (condition.type() != typeid(bool)) {
            throw std::runtime_error("If condition must be a boolean value");
        }

        if (std::any_cast<bool>(condition)) {
            return executeBlock(this, ctx->block(i));
        }
    }
    if (ctx->block().size() > ctx->expression().size()) {
        return executeBlock(this, ctx->block(ctx->block().size() - 1));
    }

    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitWhileStatement(BlagoParser::WhileStatementContext* ctx) {
    while (true) {
        auto condition = visit(ctx->expression());

        if (condition.type() != typeid(bool)) {
            throw std::runtime_error("While condition must be a boolean value");
        }

        if (!std::any_cast<bool>(condition)) {
            break;
        }

        try {
            executeBlock(this, ctx->block());
        } catch (const BreakException&) {
            break;
        } catch (const ContinueException&) {
            continue;
        }
    }

    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitForStatement(BlagoParser::ForStatementContext* ctx) {
    enterScope();

    try {
        if (ctx->forInitializer()) {
            if (ctx->forInitializer()->type()) {
                auto type = ctx->forInitializer()->type()->getText();
                auto name = ctx->forInitializer()->IDENTIFIER()->getText();
                auto value = visit(ctx->forInitializer()->expression());

                declareVariable(name, type, value);
            } else {
                auto name = ctx->forInitializer()->IDENTIFIER()->getText();
                auto value = visit(ctx->forInitializer()->expression());

                assignVariable(name, value);
            }
        }

        while (true) {
            if (ctx->expression()) {
                auto condition = visit(ctx->expression());

                if (condition.type() != typeid(bool)) {
                    throw std::runtime_error("For condition must be a boolean value");
                }

                if (!std::any_cast<bool>(condition)) {
                    break;
                }
            }

            try {
                executeBlock(this, ctx->block());
            } catch (const BreakException&) {
                break;
            } catch (const ContinueException&) {}

            if (ctx->forUpdate()) {
                auto name = ctx->forUpdate()->IDENTIFIER()->getText();
                auto value = visit(ctx->forUpdate()->expression());

                assignVariable(name, value);
            }
        }
    } catch (...) {
        exitScope();
        throw;
    }

    exitScope();
    return nullptr;
}

antlrcpp::Any BlagoInterpreter::visitBreakStatement(BlagoParser::BreakStatementContext* ctx){
    throw BreakException{};
}

antlrcpp::Any BlagoInterpreter::visitContinueStatement(BlagoParser::ContinueStatementContext* ctx){
    throw ContinueException{};
}

antlrcpp::Any BlagoInterpreter::visitExpression(BlagoParser::ExpressionContext* ctx) {
    return visit(ctx->logicalOr());
}

antlrcpp::Any BlagoInterpreter::visitReturnStatement(BlagoParser::ReturnStatementContext* ctx) {
    if (ctx->expression()) {
        throw ReturnException{toValue(visit(ctx->expression()))};
    }

    throw ReturnException{std::nullopt};
}