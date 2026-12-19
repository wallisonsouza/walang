#include "walang/lexer/lexer.hpp"
#include "walang/parser/parser.hpp"
#include <cassert>
#include <string>
int main(){
 const std::string source=R"(module game.graph
Box<T>: struct { value: T }
sum: fn(a: i32, b: i32) -> i32 {
 let result = a + b * 2
 if result > 0 { return result }
 return 0
}
)";
 walang::Lexer lexer(source);auto tokens=lexer.tokenize();assert(lexer.diagnostics().empty());
 walang::Parser parser(std::move(tokens));auto module=parser.parse();assert(module);assert(module->declarations.size()==2);
 assert(module->name=="game.graph");assert(module->path.size()==2);
 assert(module->path[0]=="game");assert(module->path[1]=="graph");

 const std::string nested=R"(module math.other
Vector: struct { x: f32, y: f32 }
)";
 walang::Lexer nestedLexer(nested);auto nestedTokens=nestedLexer.tokenize();assert(nestedLexer.diagnostics().empty());
 walang::Parser nestedParser(std::move(nestedTokens));auto nestedModule=nestedParser.parse();assert(nestedModule);
 assert(nestedModule->name=="math.other");assert(nestedModule->path.size()==2);
 assert(nestedModule->declarations.size()==1);

 const std::string noEdition=R"(module main
main: fn() {}
)";
 walang::Lexer plainLexer(noEdition);auto plainTokens=plainLexer.tokenize();assert(plainLexer.diagnostics().empty());
 walang::Parser plainParser(std::move(plainTokens));assert(plainParser.parse());

 const std::string invalid=R"(module game.
)";
 walang::Lexer invalidLexer(invalid);auto invalidTokens=invalidLexer.tokenize();
 walang::Parser invalidParser(std::move(invalidTokens));assert(!invalidParser.parse());
}
