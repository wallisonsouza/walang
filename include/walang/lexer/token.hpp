#pragma once
#include "walang/source/source_location.hpp"
#include <string>
namespace walang { enum class TokenKind{EndOfFile,Invalid,Identifier,Integer,Float,String,KwLet,KwFn,KwStruct,KwEnum,KwTrait,KwImpl,KwModule,KwImport,KwAs,KwExport,KwMut,KwSelf,KwReturn,KwIf,KwElse,KwWhile,KwFor,KwIn,KwLoop,KwBreak,KwContinue,KwTrue,KwFalse,KwType,KwWhere,LeftParen,RightParen,LeftBrace,RightBrace,LeftBracket,RightBracket,Comma,Colon,Semicolon,Dot,DotDot,Arrow,FatArrow,Plus,Minus,Star,Slash,Percent,Equal,EqualEqual,Bang,BangEqual,Less,LessEqual,Greater,GreaterEqual,Ampersand,AmpAmp,Pipe,PipePipe,PlusEqual,MinusEqual,StarEqual,SlashEqual}; struct Token{TokenKind kind=TokenKind::Invalid;std::string lexeme;SourceSpan span{};};const char* tokenName(TokenKind); }
