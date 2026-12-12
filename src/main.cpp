#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>

#include "antlr4-runtime.h"
#include "BlagoLexer.h"
#include "BlagoParser.h"
#include "errors/BlagoErrorListener.h"
#include "interpreter/BlagoInterpreter.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: blago <source-file>\n";
        return 1;
    }
    std::ifstream sourceFile(argv[1]);
    if(!sourceFile.is_open()) {
        std::cerr << "Error: Could not open source file " 
                  << argv[1] << "\n";
        return 1;
    }
    std::stringstream buffer;
    buffer << sourceFile.rdbuf();

    std::string sourceCode = buffer.str();

    antlr4::ANTLRInputStream input(sourceCode);

    BlagoLexer lexer(&input);
    
    BlagoErrorListener errorListener;
    lexer.removeErrorListeners();
    lexer.addErrorListener(&errorListener);

    antlr4::CommonTokenStream tokens(&lexer);
    
    BlagoParser parser(&tokens);
    parser.removeErrorListeners();
    parser.addErrorListener(&errorListener);

    auto* tree = parser.program();

    if (errorListener.getLexerErrors() > 0 || errorListener.getParserErrors() > 0) {
        std::cerr << "Failed with: " 
                  << errorListener.getLexerErrors() << " lexer errors and "
                  << errorListener.getParserErrors() << " parser errors.\n";
        std::cerr << "  Lexer errors:\n";
        for (const auto& msg : errorListener.getLexerErrorMessages()) {
            std::cerr << "    " << msg << "\n";
        }
        std::cerr << "  Parser errors:\n";
        for (const auto& msg : errorListener.getParserErrorMessages()) {
            std::cerr << "    " << msg << "\n";
        }
        return 1;
    }
    BlagoInterpreter interpreter;

    try {
        interpreter.visit(tree);
    } catch (const std::runtime_error& error) {
        std::cerr << "Runtime error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}