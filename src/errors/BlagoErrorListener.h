#pragma once

#include "antlr4-runtime.h"
#include <vector>

class BlagoErrorListener : public antlr4::BaseErrorListener {
public:
    void syntaxError(
        antlr4::Recognizer* recognizer,
        antlr4::Token* offendingSymbol,
        size_t line,
        size_t charPositionInLine,
        const std::string& msg,
        std::exception_ptr e
    ) override;
    size_t getLexerErrors() const { return lexerErrors; }
    size_t getParserErrors() const { return parserErrors; }
    const std::vector<std::string>& getLexerErrorMessages() const { return lexerErrorMessages; }
    const std::vector<std::string>& getParserErrorMessages() const { return parserErrorMessages; }
private:
    size_t lexerErrors = 0;
    size_t parserErrors = 0;
    std::vector<std::string> lexerErrorMessages;
    std::vector<std::string> parserErrorMessages;
};