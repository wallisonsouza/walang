#include "walang/lexer/lexer.hpp"
#include "walang/parser/parser.hpp"
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <string_view>
int main(int argc,char**argv){
 if(argc!=2||std::string_view(argv[1])=="--help"){std::cout<<"Walang compiler front-end\nUsage: walang <source.wal>\n";return argc==2?0:2;}
 std::ifstream file(argv[1]);if(!file){std::cerr<<"error: cannot open "<<argv[1]<<"\n";return 1;}
 std::string source{std::istreambuf_iterator<char>(file),{}};
 walang::Lexer lexer(source);auto tokens=lexer.tokenize();
 if(!lexer.diagnostics().empty()){for(const auto&d:lexer.diagnostics())std::cerr<<argv[1]<<":"<<d.location.line<<":"<<d.location.column<<": error: "<<d.message<<"\n";return 1;}
 walang::Parser parser(std::move(tokens));auto module=parser.parse();
 if(!module){for(const auto&d:parser.diagnostics())std::cerr<<argv[1]<<":"<<d.location.line<<":"<<d.location.column<<": error: "<<d.message<<"\n";return 1;}
 std::cout<<"parsed "<<module->declarations.size()<<" declarations";
 if(!module->edition.empty())std::cout<<" (edition "<<module->edition<<")";
 if(!module->name.empty())std::cout<<" in module "<<module->name;
 std::cout<<"\n";return 0;
}