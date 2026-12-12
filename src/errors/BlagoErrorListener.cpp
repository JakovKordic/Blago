#include <iostream>
#include "BlagoErrorListener.h"
#include "BlagoLexer.h"
#include "BlagoParser.h"

void BlagoErrorListener::syntaxError(
    antlr4::Recognizer* recognizer,
    antlr4::Token* offendingSymbol,
    size_t line,
    size_t charPositionInLine,
    const std::string& msg,
    std::exception_ptr e
) {
    std::string errorMessage = "Syntax Error [" + std::to_string(line) + ":" + std::to_string(charPositionInLine) + "]: " + msg;
    if (dynamic_cast<BlagoLexer*>(recognizer)) {
        lexerErrors++;
        lexerErrorMessages.push_back(errorMessage);
    } else if (dynamic_cast<BlagoParser*>(recognizer)) {
        parserErrors++;
        parserErrorMessages.push_back(errorMessage);
    }
}