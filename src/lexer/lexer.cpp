#include "walang/lexer/lexer.hpp"
#include <cctype>
#include <unordered_map>
namespace walang {
Lexer::Lexer(std::string_view s):source_(s){}
bool Lexer::atEnd()const{return current_.offset>=source_.size();}
char Lexer::peek(std::size_t n)const{return current_.offset+n<source_.size()?source_[current_.offset+n]:'\0';}
char Lexer::advance(){char c=source_[current_.offset++];if(c=='\n'){++current_.line;current_.column=1;}else ++current_.column;return c;}
bool Lexer::match(char c){if(peek()!=c)return false;advance();return true;}
void Lexer::report(SourceLocation p,std::string m){diagnostics_.push_back({Severity::Error,p,std::move(m)});}
void Lexer::add(std::vector<Token>&o,TokenKind k,SourceLocation s){o.push_back({k,std::string(source_.substr(s.offset,current_.offset-s.offset)),{s,current_}});}
void Lexer::skipTrivia(){
 for(;;){
  while(std::isspace(static_cast<unsigned char>(peek())))advance();
  if(peek()=='/'&&peek(1)=='/'){while(!atEnd()&&advance()!='\n'){}continue;}
  if(peek()=='/'&&peek(1)=='*'){auto start=current_;advance();advance();int depth=1;
   while(!atEnd()&&depth){if(peek()=='/'&&peek(1)=='*'){advance();advance();++depth;}else if(peek()=='*'&&peek(1)=='/'){advance();advance();--depth;}else advance();}
   if(depth)report(start,"unterminated block comment");continue;}
  break;
 }
}
void Lexer::scanToken(std::vector<Token>&out){
 SourceLocation start=current_;char c=advance();
 if(std::isalpha(static_cast<unsigned char>(c))||c=='_'){
  while(std::isalnum(static_cast<unsigned char>(peek()))||peek()=='_')advance();
  std::string word(source_.substr(start.offset,current_.offset-start.offset));
  static const std::unordered_map<std::string,TokenKind> words={
   {"let",TokenKind::KwLet},{"export",TokenKind::KwExport},{"fn",TokenKind::KwFn},{"struct",TokenKind::KwStruct},
   {"enum",TokenKind::KwEnum},{"trait",TokenKind::KwTrait},{"impl",TokenKind::KwImpl},{"module",TokenKind::KwModule},{"import",TokenKind::KwImport},{"as",TokenKind::KwAs},
   {"mut",TokenKind::KwMut},{"self",TokenKind::KwSelf},{"return",TokenKind::KwReturn},
   {"if",TokenKind::KwIf},{"else",TokenKind::KwElse},{"while",TokenKind::KwWhile},{"for",TokenKind::KwFor},
   {"in",TokenKind::KwIn},{"loop",TokenKind::KwLoop},{"break",TokenKind::KwBreak},{"continue",TokenKind::KwContinue},
   {"true",TokenKind::KwTrue},{"false",TokenKind::KwFalse},{"type",TokenKind::KwType},{"where",TokenKind::KwWhere}};
  auto it=words.find(word);add(out,it==words.end()?TokenKind::Identifier:it->second,start);return;
 }
 if(std::isdigit(static_cast<unsigned char>(c))){
  while(std::isalnum(static_cast<unsigned char>(peek()))||peek()=='_')advance();
  TokenKind kind=TokenKind::Integer;
  if(peek()=='.'&&peek(1)!='.'){kind=TokenKind::Float;advance();while(std::isdigit(static_cast<unsigned char>(peek()))||peek()=='_')advance();}
  add(out,kind,start);return;
 }
 if(c=='"'){
  bool closed=false;while(!atEnd()){if(peek()=='\\'){advance();if(!atEnd())advance();}else if(advance()=='"'){closed=true;break;}}
  if(!closed)report(start,"unterminated string literal");add(out,closed?TokenKind::String:TokenKind::Invalid,start);return;
 }
 TokenKind k=TokenKind::Invalid;
 switch(c){
  case '(':k=TokenKind::LeftParen;break;case ')':k=TokenKind::RightParen;break;case '{':k=TokenKind::LeftBrace;break;case '}':k=TokenKind::RightBrace;break;
  case '[':k=TokenKind::LeftBracket;break;case ']':k=TokenKind::RightBracket;break;case ',':k=TokenKind::Comma;break;case ':':k=TokenKind::Colon;break;
  case ';':k=TokenKind::Semicolon;break;case '.':k=match('.')?TokenKind::DotDot:TokenKind::Dot;break;
  case '+':k=match('=')?TokenKind::PlusEqual:TokenKind::Plus;break;case '-':k=match('>')?TokenKind::Arrow:(match('=')?TokenKind::MinusEqual:TokenKind::Minus);break;
  case '*':k=match('=')?TokenKind::StarEqual:TokenKind::Star;break;case '/':k=match('=')?TokenKind::SlashEqual:TokenKind::Slash;break;case '%':k=TokenKind::Percent;break;
  case '=':k=match('=')?TokenKind::EqualEqual:(match('>')?TokenKind::FatArrow:TokenKind::Equal);break;
  case '!':k=match('=')?TokenKind::BangEqual:TokenKind::Bang;break;case '<':k=match('=')?TokenKind::LessEqual:TokenKind::Less;break;case '>':k=match('=')?TokenKind::GreaterEqual:TokenKind::Greater;break;
  case '&':k=match('&')?TokenKind::AmpAmp:TokenKind::Ampersand;break;case '|':k=match('|')?TokenKind::PipePipe:TokenKind::Pipe;break;
 }
 if(k==TokenKind::Invalid)report(start,"unexpected character");
 add(out,k,start);
}
std::vector<Token> Lexer::tokenize(){std::vector<Token> out;while(!atEnd()){skipTrivia();if(!atEnd())scanToken(out);}out.push_back({TokenKind::EndOfFile,"",{current_,current_}});return out;}
}
