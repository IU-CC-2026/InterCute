#include "lexer/lexer.h"
#include "parser/adapter.h"
#include "parser/parser.hpp"
#include "semantic/analyzer/semantic_analyzer.h"
#include "semantic/optimizer/optimizer.h"
#include "interpreter/interpreter.h"

#include <iostream>
#include <fstream>
#include <sstream>


int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: ./cute-compiler <filename>\n";
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "Failed to open: " << argv[1] << '\n';
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string source = buffer.str();

    try {
        Lexer lexer(source);
        set_lexer(&lexer);

        std::string parser_error;
        Program* root = nullptr;
        int parse_result = yyparse(root, parser_error);

        if (parse_result == 0 && root != nullptr) {
            SemanticAnalyzer analyzer; 
            std::vector<SemanticError> errors = analyzer.analyze(root); 

            if (errors.empty()) {
                Optimizer optimizer;
                optimizer.optimize(root);

                Interpreter interpreter;
                interpreter.interpret(root);
            } else {
                for (const SemanticError& error : errors) {
                    std::cerr << error.what() << '\n';
                }
            }
        } else {
            std::cerr << (parser_error.empty() ? "Parser Error" : parser_error) << '\n';
        }

        delete root;
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
    }

    return 0;
}
