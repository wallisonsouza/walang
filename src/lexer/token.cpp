#include "walang/lexer/token.hpp"
namespace walang {
const char* tokenName(TokenKind k) {
 switch(k) {
#define T(x) case TokenKind::x: return #x
 T(EndOfFile);T(Invalid);T(Identifier);T(Integer);T(Float);T(String);
 T(KwLet);T(KwExport);T(KwFn);T(KwStruct);T(KwEnum);T(KwTrait);T(KwImpl);T(KwModule);T(KwImport);T(KwAs);
 T(KwMut);T(KwSelf);T(KwReturn);T(KwIf);T(KwElse);T(KwWhile);T(KwFor);T(KwIn);T(KwLoop);
 T(KwBreak);T(KwContinue);T(KwTrue);T(KwFalse);T(KwType);T(KwWhere);
 T(LeftParen);T(RightParen);T(LeftBrace);T(RightBrace);T(LeftBracket);T(RightBracket);
 T(Comma);T(Colon);T(Semicolon);T(Dot);T(DotDot);T(Arrow);T(FatArrow);
 T(Plus);T(Minus);T(Star);T(Slash);T(Percent);T(Equal);T(EqualEqual);T(Bang);T(BangEqual);
 T(Less);T(LessEqual);T(Greater);T(GreaterEqual);T(Ampersand);T(AmpAmp);T(Pipe);T(PipePipe);
 T(PlusEqual);T(MinusEqual);T(StarEqual);T(SlashEqual);
#undef T
 } return "unknown";
}
}
