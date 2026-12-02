#!/bin/bash

cd "$(dirname "$0")" || exit 1

bison -d -o parser/parser.cpp parser/parser.y || exit 1

g++ test.cpp lexer/lexer.cpp ast/ast.cpp \
    parser/adapter.cpp parser/parser.cpp \
    semantic/analyzer/semantic_analyzer.cpp \
    semantic/optimizer/optimizer.cpp \
    interpreter/interpreter.cpp \
    -o cute_compiler_test || exit 1

./cute_compiler_test