#include "walang/lexer/lexer.hpp"
#include "walang/parser/parser.hpp"
#include <cassert>
#include <string>
int main(){
 const std::string source=R"(edition = "2026"
module test
Box<T>: struct { value: T }
sum: fn(a: i32, b: i32) -> i32 {
 let result = a + b * 2
 if result > 0 { return result }
 return 0
}
)";
 walang::Lexer lexer(source);auto tokens=lexer.tokenize();assert(lexer.diagnostics().empty());
 walang::Parser parser(std::move(tokens));auto module=parser.parse();assert(module);assert(module->declarations.size()==2);
}