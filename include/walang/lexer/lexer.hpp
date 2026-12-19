#pragma once
#include "walang/diagnostic/diagnostic.hpp"
#include "walang/lexer/token.hpp"
#include <string_view>
#include <vector>
namespace walang { class Lexer{public:explicit Lexer(std::string_view);std::vector<Token> tokenize();const Diagnostics& diagnostics()const{return diagnostics_;}private:bool atEnd()const;char peek(std::size_t=0)const;char advance();bool match(char);void skipTrivia();void scanToken(std::vector<Token>&);void add(std::vector<Token>&,TokenKind,SourceLocation);void report(SourceLocation,std::string);std::string_view source_;SourceLocation current_{};Diagnostics diagnostics_;}; }