#include <algorithm>
#include <cctype>
#include <utility>
#include <fstream>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <sstream>

namespace walang {
enum class K { End, Id, Number, String, Let, Var, Fn, Struct, Enum, Trait, Impl, Module, Edition, Mut, Self, Return, If, Else, While, For, In, Type, LParen, RParen, LBrace, RBrace, LBracket, RBracket, Comma, Colon, Semi, Dot, Arrow, Plus, Minus, Star, Slash, Equal, Less, Greater, Amp, Pipe, Other };
struct Pos { size_t line=1, col=1; };
struct Tok { K kind; std::string text; Pos pos; };

class Lexer {
public:
 explicit Lexer(std::string_view s): s_(s) {}
 std::vector<Tok> run() {
  std::vector<Tok> out;
  while (i_<s_.size()) {
   if (std::isspace((unsigned char)s_[i_])) { step(); continue; }
   if (s_[i_]=='/' && i_+1<s_.size() && s_[i_+1]=='/') { while(i_<s_.size() && step()!='\n'){} continue; }
   Pos p{line_,col_}; char c=step();
   if (std::isalpha((unsigned char)c)||c=='_') {
    size_t b=i_-1; while(i_<s_.size()&&(std::isalnum((unsigned char)s_[i_])||s_[i_]=='_')) step();
    std::string t(s_.substr(b,i_-b)); out.push_back({kw(t),t,p}); continue;
   }
   if (std::isdigit((unsigned char)c)) { size_t b=i_-1; while(i_<s_.size()&&(std::isalnum((unsigned char)s_[i_])||s_[i_]=='_')) step(); out.push_back({K::Number,std::string(s_.substr(b,i_-b)),p}); continue; }
   if (c=='"') { size_t b=i_-1; while(i_<s_.size()&&s_[i_]!='"') { if(s_[i_]=='\\'&&i_+1<s_.size()) step(); step(); } if(i_<s_.size()) step(); out.push_back({K::String,std::string(s_.substr(b,i_-b)),p}); continue; }
   K k=K::Other; std::string text(1,c);
   switch(c) {
    case '(':k=K::LParen;break; case ')':k=K::RParen;break; case '{':k=K::LBrace;break; case '}':k=K::RBrace;break;
    case '[':k=K::LBracket;break; case ']':k=K::RBracket;break; case ',':k=K::Comma;break; case ':':k=K::Colon;break;
    case ';':k=K::Semi;break; case '.':k=K::Dot;break; case '+':k=K::Plus;break; case '-':if(match('>')){k=K::Arrow;text="->";}else k=K::Minus;break;
    case '*':k=K::Star;break; case '/':k=K::Slash;break; case '=':k=K::Equal;break; case '<':k=K::Less;break; case '>':k=K::Greater;break;
    case '&':k=K::Amp;break; case '|':k=K::Pipe;break;
   }
   out.push_back({k,text,p});
  }
  out.push_back({K::End,"",{line_,col_}}); return out;
 }
private:
 char step(){char c=s_[i_++];if(c=='\n'){++line_;col_=1;}else ++col_;return c;}
 bool match(char c){if(i_<s_.size()&&s_[i_]==c){step();return true;}return false;}
 static K kw(const std::string&t){
  if(t=="let")return K::Let;if(t=="var")return K::Var;if(t=="fn")return K::Fn;if(t=="struct")return K::Struct;
  if(t=="enum")return K::Enum;if(t=="trait")return K::Trait;if(t=="impl")return K::Impl;if(t=="module")return K::Module;
  if(t=="edition")return K::Edition;if(t=="mut")return K::Mut;if(t=="self")return K::Self;if(t=="return")return K::Return;
  if(t=="if")return K::If;if(t=="else")return K::Else;if(t=="while")return K::While;if(t=="for")return K::For;if(t=="in")return K::In;
  if(t=="type")return K::Type;return K::Id;
 }
 std::string_view s_;size_t i_=0,line_=1,col_=1;
};

struct Diag { Pos pos; std::string message; };
struct Parser {
 explicit Parser(std::vector<Tok> t):ts(std::move(t)){}
 bool run(){
  while(!is(K::End)){size_t old=i;
   if(take(K::Edition)){need(K::Equal,"expected '=' after edition");need(K::String,"expected edition string");take(K::Semi);}
   else if(take(K::Module)){need(K::Id,"expected module name");take(K::Semi);}
   else if(take(K::Impl)){typeName();need(K::LBrace,"expected '{' after impl");members();}
   else declaration();
   if(old==i){err(peek(),"unable to parse declaration");++i;}
  } return errors.empty();
 }
 void print()const{for(auto&d:errors)std::cerr<<d.pos.line<<":"<<d.pos.col<<": error: "<<d.message<<"\n";}
private:
 const Tok&peek(size_t n=0)const{return ts[std::min(i+n,ts.size()-1)];}
 bool is(K k)const{return peek().kind==k;} bool take(K k){if(!is(k))return false;++i;return true;}
 void err(const Tok&t,std::string m){errors.push_back({t.pos,std::move(m)});}
 bool need(K k,const char*m){if(take(k))return true;err(peek(),m);return false;}
 void typeName(){if(need(K::Id,"expected type name")&&take(K::Less)){do{type();}while(take(K::Comma));need(K::Greater,"expected '>'");}}
 void type(){if(take(K::Star)||take(K::Amp))take(K::Mut);need(K::Id,"expected type");if(take(K::Less)){do{type();}while(take(K::Comma));need(K::Greater,"expected '>'");}}
 void generics(){if(!take(K::Less))return;do{need(K::Id,"expected generic parameter");if(take(K::Colon)){need(K::Id,"expected trait bound");while(take(K::Plus))need(K::Id,"expected trait bound");}}while(take(K::Comma));need(K::Greater,"expected '>'");}
 void declaration(){
  if(!need(K::Id,"expected declaration name"))return;
  generics();need(K::Colon,"expected ':' after declaration name");
  if(take(K::Struct)){need(K::LBrace,"expected '{'");while(!is(K::RBrace)&&!is(K::End)){need(K::Id,"expected field");need(K::Colon,"expected ':' after field");type();if(!take(K::Comma))take(K::Semi);}need(K::RBrace,"expected '}'");}
  else if(take(K::Enum)){need(K::LBrace,"expected '{'");while(!is(K::RBrace)&&!is(K::End)){need(K::Id,"expected variant");if(take(K::LParen)){while(!is(K::RParen)&&!is(K::End)){type();if(!take(K::Comma))break;}need(K::RParen,"expected ')'");}if(!take(K::Comma))take(K::Semi);}need(K::RBrace,"expected '}'");}
  else if(take(K::Trait)){need(K::LBrace,"expected '{'");members();}
  else if(take(K::Impl)){typeName();need(K::LBrace,"expected '{'");members();}
  else if(take(K::Fn)){function();}
  else if(take(K::Type)){need(K::Equal,"expected '=' in type alias");type();take(K::Semi);}
  else err(peek(),"expected struct, enum, trait, impl, fn or type");
 }
 void members(){while(!is(K::RBrace)&&!is(K::End)){size_t old=i;if(!need(K::Id,"expected method name")){++i;continue;}generics();need(K::Colon,"expected ':' after method name");need(K::Fn,"expected 'fn'");function();if(i==old)++i;}need(K::RBrace,"expected '}'");}
 void function(){
  need(K::LParen,"expected '('");while(!is(K::RParen)&&!is(K::End)){
   take(K::Mut);
   if(!take(K::Self)){need(K::Id,"expected parameter name");need(K::Colon,"expected ':' after parameter");type();}
   if(!take(K::Comma))break;
  }need(K::RParen,"expected ')'");
  if(take(K::Arrow))type();
  if(take(K::LBrace))skipBlock();else take(K::Semi);
 }
 void skipBlock(){int depth=1;while(!is(K::End)&&depth){if(take(K::LBrace))++depth;else if(take(K::RBrace))--depth;else ++i;}}
 std::vector<Tok>ts;size_t i=0;std::vector<Diag>errors;
};
}

int main(int argc,char**argv){
 if(argc!=2||std::string_view(argv[1])=="--help"){std::cout<<"Walang syntax checker prototype\nUsage: walang <file.wal>\n";return argc==2?0:2;}
 std::ifstream f(argv[1]);if(!f){std::cerr<<"error: cannot open "<<argv[1]<<"\n";return 1;}
 std::ostringstream ss;ss<<f.rdbuf();const std::string source=ss.str();
 walang::Lexer lexer(source);walang::Parser parser(lexer.run());
 if(!parser.run()){parser.print();return 1;}
 std::cout<<"syntax OK: "<<argv[1]<<"\n";return 0;
}
