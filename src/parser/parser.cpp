#include "walang/parser/parser.hpp"
#include <algorithm>
#include <utility>
namespace walang {
using namespace ast;
Parser::Parser(std::vector<Token> t):tokens_(std::move(t)){}
const Token& Parser::peek(std::size_t n)const{return tokens_[std::min(current_+n,tokens_.size()-1)];}
bool Parser::check(TokenKind k)const{return peek().kind==k;}
bool Parser::match(TokenKind k){if(!check(k))return false;advance();return true;}
Token Parser::advance(){Token t=peek();if(!check(TokenKind::EndOfFile))++current_;return t;}
bool Parser::consume(TokenKind k,const char*m){if(match(k))return true;report(peek(),m);return false;}
void Parser::report(const Token&t,std::string m){diagnostics_.push_back({Severity::Error,t.span.begin,std::move(m)});}
void Parser::synchronize(){while(!check(TokenKind::EndOfFile)){if(match(TokenKind::Semicolon))return;if(check(TokenKind::KwLet)||check(TokenKind::KwFn)||check(TokenKind::KwStruct)||check(TokenKind::KwEnum)||check(TokenKind::KwTrait)||check(TokenKind::KwImpl))return;advance();}}
std::unique_ptr<Module> Parser::parse(){
 auto module=std::make_unique<Module>();
 while(!check(TokenKind::EndOfFile)){
  if(match(TokenKind::KwImport)){
   Import item;item.span.begin=tokens_[current_-1].span.begin;
   if(!check(TokenKind::Identifier)){report(peek(),"expected module path after 'import'");synchronize();continue;}
   item.path.push_back(advance().lexeme);
   while(match(TokenKind::Dot)){
    if(!check(TokenKind::Identifier)){report(peek(),"expected module name after '.' in import");break;}
    item.path.push_back(advance().lexeme);
   }
   for(std::size_t i=0;i<item.path.size();++i){if(i)item.name+='.';item.name+=item.path[i];}
   if(match(TokenKind::KwAs)){
    if(check(TokenKind::Identifier))item.alias=advance().lexeme;
    else report(peek(),"expected import alias after 'as'");
   }
   item.span.end=peek().span.begin;match(TokenKind::Semicolon);
   module->imports.push_back(std::move(item));continue;
  }
  if(match(TokenKind::KwModule)){
   if(!module->path.empty()){report(peek(),"module declaration may only appear once");synchronize();continue;}
   if(!check(TokenKind::Identifier)){report(peek(),"expected module name");synchronize();continue;}
   module->path.push_back(advance().lexeme);
   while(match(TokenKind::Dot)){
    if(!check(TokenKind::Identifier)){report(peek(),"expected module name after '.'");break;}
    module->path.push_back(advance().lexeme);
   }
   for(std::size_t i=0;i<module->path.size();++i){if(i)module->name+='.';module->name+=module->path[i];}
   match(TokenKind::Semicolon);continue;
  }
  auto before=current_;auto decl=parseDeclaration();if(decl)module->declarations.push_back(std::move(decl));if(current_==before){report(peek(),"unable to parse declaration");advance();}if(!diagnostics_.empty()&&!decl)synchronize();
 }
 if(!diagnostics_.empty())return nullptr;return module;
}
std::vector<GenericParameter> Parser::parseGenerics(){
 std::vector<GenericParameter> out;if(!match(TokenKind::Less))return out;
 do{Token name=peek();if(!consume(TokenKind::Identifier,"expected generic parameter name"))break;GenericParameter p;p.name=name.lexeme;p.span=name.span;
  if(match(TokenKind::Colon)){do{if(check(TokenKind::Identifier))p.bounds.push_back(advance().lexeme);else{report(peek(),"expected trait bound");break;}}while(match(TokenKind::Plus));}
  out.push_back(std::move(p));
 }while(match(TokenKind::Comma));
 consume(TokenKind::Greater,"expected '>' after generic parameters");return out;
}
std::unique_ptr<TypeSyntax> Parser::parseType(){
 auto t=std::make_unique<TypeSyntax>();t->span.begin=peek().span.begin;
 if(match(TokenKind::Star)){t->pointer=true;}
 else if(match(TokenKind::Ampersand)){t->reference=true;t->mutableReference=match(TokenKind::KwMut);}
 if(check(TokenKind::Identifier)||check(TokenKind::KwSelf))t->name=advance().lexeme;else{report(peek(),"expected type name");return t;}
 if(match(TokenKind::Less)){do{t->arguments.push_back(parseType());}while(match(TokenKind::Comma));consume(TokenKind::Greater,"expected '>' after type arguments");}
 t->span.end=peek().span.begin;return t;
}
DeclPtr Parser::parseDeclaration(){
 const bool exported=match(TokenKind::KwExport);
 if(!check(TokenKind::Identifier)){report(peek(),exported?"expected declaration after 'export'":"expected declaration name");return nullptr;}
 Token name=advance();auto generics=parseGenerics();consume(TokenKind::Colon,"expected ':' after declaration name");
 DeclPtr declaration;
 if(match(TokenKind::KwStruct))declaration=parseStruct(name.lexeme,std::move(generics),name.span.begin);
 else if(match(TokenKind::KwEnum))declaration=parseEnum(name.lexeme,std::move(generics),name.span.begin);
 else if(match(TokenKind::KwTrait))declaration=parseTrait(name.lexeme,std::move(generics),name.span.begin);
 else if(match(TokenKind::KwFn))declaration=parseFunctionDeclaration(name.lexeme,std::move(generics),name.span.begin);
 else if(match(TokenKind::KwImpl))declaration=parseImpl(name.lexeme,std::move(generics),name.span.begin);
 else if(match(TokenKind::KwType)){auto d=std::make_unique<TypeAliasDecl>();d->kind=Declaration::Kind::TypeAlias;d->name=name.lexeme;d->generics=std::move(generics);d->span.begin=name.span.begin;consume(TokenKind::Equal,"expected '=' in type alias");d->type=parseType();d->span.end=peek().span.begin;match(TokenKind::Semicolon);declaration=std::move(d);}
 else {report(peek(),"expected struct, enum, trait, fn, impl or type after ':'");return nullptr;}
 if(declaration)declaration->exported=exported;
 return declaration;
}
DeclPtr Parser::parseStruct(std::string name,std::vector<GenericParameter> generics,SourceLocation start){
 auto d=std::make_unique<StructDecl>();d->kind=Declaration::Kind::Struct;d->name=std::move(name);d->generics=std::move(generics);d->span.begin=start;consume(TokenKind::LeftBrace,"expected '{' after struct");
 while(!check(TokenKind::RightBrace)&&!check(TokenKind::EndOfFile)){Token f=peek();if(!consume(TokenKind::Identifier,"expected field name")){synchronize();continue;}consume(TokenKind::Colon,"expected ':' after field name");FieldDecl field;field.name=f.lexeme;field.span=f.span;field.type=parseType();d->fields.push_back(std::move(field));if(!match(TokenKind::Comma))match(TokenKind::Semicolon);}
 consume(TokenKind::RightBrace,"expected '}' after struct fields");d->span.end=peek().span.begin;return d;
}
DeclPtr Parser::parseEnum(std::string name,std::vector<GenericParameter> generics,SourceLocation start){
 auto d=std::make_unique<EnumDecl>();d->kind=Declaration::Kind::Enum;d->name=std::move(name);d->generics=std::move(generics);d->span.begin=start;consume(TokenKind::LeftBrace,"expected '{' after enum");
 while(!check(TokenKind::RightBrace)&&!check(TokenKind::EndOfFile)){Token v=peek();if(!consume(TokenKind::Identifier,"expected enum variant")){synchronize();continue;}EnumVariant item;item.name=v.lexeme;item.span=v.span;
  if(match(TokenKind::LeftParen)){if(!check(TokenKind::RightParen))do{item.payload.push_back(parseType());}while(match(TokenKind::Comma));consume(TokenKind::RightParen,"expected ')' after variant payload");}
  d->variants.push_back(std::move(item));if(!match(TokenKind::Comma))match(TokenKind::Semicolon);
 }consume(TokenKind::RightBrace,"expected '}' after enum");d->span.end=peek().span.begin;return d;
}
DeclPtr Parser::parseTrait(std::string name,std::vector<GenericParameter> generics,SourceLocation start){
 auto d=std::make_unique<TraitDecl>();d->kind=Declaration::Kind::Trait;d->name=std::move(name);d->generics=std::move(generics);d->span.begin=start;consume(TokenKind::LeftBrace,"expected '{' after trait");
 while(!check(TokenKind::RightBrace)&&!check(TokenKind::EndOfFile)){Token n=peek();if(!consume(TokenKind::Identifier,"expected trait method name")){synchronize();continue;}auto g=parseGenerics();consume(TokenKind::Colon,"expected ':' after method name");consume(TokenKind::KwFn,"expected 'fn'");d->methods.push_back(parseFunction(n.lexeme,std::move(g),n.span.begin));}
 consume(TokenKind::RightBrace,"expected '}' after trait");return d;
}
DeclPtr Parser::parseFunctionDeclaration(std::string name,std::vector<GenericParameter> g,SourceLocation start){
 auto d=std::make_unique<FunctionDeclaration>();d->kind=Declaration::Kind::Function;d->name=name;d->generics=g;d->function=parseFunction(std::move(name),std::move(g),start);d->span.begin=start;return d;
}
FunctionDecl Parser::parseFunction(std::string name,std::vector<GenericParameter> g,SourceLocation start){
 FunctionDecl f;f.name=std::move(name);f.generics=std::move(g);f.span.begin=start;consume(TokenKind::LeftParen,"expected '(' after fn");
 while(!check(TokenKind::RightParen)&&!check(TokenKind::EndOfFile)){Parameter p;p.span.begin=peek().span.begin;p.mutableSelf=match(TokenKind::KwMut);
  if(match(TokenKind::KwSelf)){p.name="self";p.isSelf=true;}else{if(check(TokenKind::Identifier))p.name=advance().lexeme;else report(peek(),"expected parameter name");consume(TokenKind::Colon,"expected ':' after parameter name");p.type=parseType();}
  p.span.end=peek().span.begin;f.parameters.push_back(std::move(p));if(!match(TokenKind::Comma))break;
 }
 consume(TokenKind::RightParen,"expected ')' after parameters");if(match(TokenKind::Arrow))f.returnType=parseType();if(check(TokenKind::LeftBrace))f.body=parseBlock();else match(TokenKind::Semicolon);f.span.end=peek().span.begin;return f;
}
DeclPtr Parser::parseImpl(std::string target,std::vector<GenericParameter> generics,SourceLocation start){
 auto d=std::make_unique<ImplDecl>();d->name=target;d->generics=std::move(generics);d->span.begin=start;
 d->target=std::make_unique<TypeSyntax>();d->target->name=std::move(target);
 if(!check(TokenKind::LeftBrace))d->trait=parseType();
 d->kind=d->trait?Declaration::Kind::TraitImpl:Declaration::Kind::InherentImpl;
 consume(TokenKind::LeftBrace,"expected '{' after implementation target");
 while(!check(TokenKind::RightBrace)&&!check(TokenKind::EndOfFile)){Token n=peek();if(!consume(TokenKind::Identifier,"expected method name")){synchronize();continue;}auto g=parseGenerics();consume(TokenKind::Colon,"expected ':' after method name");consume(TokenKind::KwFn,"expected 'fn'");d->methods.push_back(parseFunction(n.lexeme,std::move(g),n.span.begin));}
 consume(TokenKind::RightBrace,"expected '}' after implementation");return d;
}
std::unique_ptr<BlockStmt> Parser::parseBlock(){
 auto b=std::make_unique<BlockStmt>();b->span.begin=peek().span.begin;consume(TokenKind::LeftBrace,"expected '{'");
 while(!check(TokenKind::RightBrace)&&!check(TokenKind::EndOfFile)){auto before=current_;auto s=parseStatement();if(s)b->statements.push_back(std::move(s));if(before==current_){report(peek(),"unable to parse statement");advance();}}
 consume(TokenKind::RightBrace,"expected '}' after block");b->span.end=peek().span.begin;return b;
}
StmtPtr Parser::parseStatement(){
 Token start=peek();
 if(match(TokenKind::KwLet)){bool mut=match(TokenKind::KwMut);auto s=std::make_unique<BindingStmt>();s->mutableBinding=mut;s->span.begin=start.span.begin;if(check(TokenKind::Identifier))s->name=advance().lexeme;else report(peek(),"expected variable name");if(match(TokenKind::Colon))s->type=parseType();if(match(TokenKind::Equal))s->initializer=parseExpression();if(!s->initializer&&!s->type)report(peek(),"binding requires a type or initializer");match(TokenKind::Semicolon);s->span.end=peek().span.begin;return s;}
 if(match(TokenKind::KwReturn)){auto s=std::make_unique<ReturnStmt>();s->span.begin=start.span.begin;if(!check(TokenKind::RightBrace)&&!check(TokenKind::Semicolon))s->value=parseExpression();match(TokenKind::Semicolon);return s;}
 if(match(TokenKind::KwIf)){auto s=std::make_unique<IfStmt>();s->span.begin=start.span.begin;s->condition=parseExpression();s->thenBlock=parseBlock();if(match(TokenKind::KwElse)){if(check(TokenKind::KwIf))s->elseBranch=parseStatement();else s->elseBranch=parseBlock();}return s;}
 if(match(TokenKind::KwWhile)){auto s=std::make_unique<WhileStmt>();s->condition=parseExpression();s->body=parseBlock();return s;}
 if(match(TokenKind::KwFor)){auto s=std::make_unique<ForStmt>();if(check(TokenKind::Identifier))s->variable=advance().lexeme;else report(peek(),"expected loop variable");consume(TokenKind::KwIn,"expected 'in' in for loop");s->iterable=parseExpression();s->body=parseBlock();return s;}
 if(match(TokenKind::KwLoop)){auto s=std::make_unique<LoopStmt>();s->body=parseBlock();return s;}
 if(match(TokenKind::KwBreak)||match(TokenKind::KwContinue)){auto s=std::make_unique<JumpStmt>();s->isBreak=tokens_[current_-1].kind==TokenKind::KwBreak;match(TokenKind::Semicolon);return s;}
 if(check(TokenKind::LeftBrace))return parseBlock();
 auto s=std::make_unique<ExprStmt>();s->span.begin=start.span.begin;s->expression=parseExpression();match(TokenKind::Semicolon);return s;
}
int Parser::precedence(TokenKind k)const{
 switch(k){case TokenKind::Equal:case TokenKind::PlusEqual:case TokenKind::MinusEqual:case TokenKind::StarEqual:case TokenKind::SlashEqual:return 1;
 case TokenKind::PipePipe:return 2;case TokenKind::AmpAmp:return 3;case TokenKind::EqualEqual:case TokenKind::BangEqual:return 4;
 case TokenKind::Less:case TokenKind::LessEqual:case TokenKind::Greater:case TokenKind::GreaterEqual:return 5;
 case TokenKind::Plus:case TokenKind::Minus:case TokenKind::DotDot:return 6;case TokenKind::Star:case TokenKind::Slash:case TokenKind::Percent:return 7;default:return 0;}
}
ExprPtr Parser::parseExpression(int min){
 auto left=parsePostfix(parsePrefix());
 while(precedence(peek().kind)>=min){Token op=advance();int p=precedence(op.kind);auto right=parseExpression(p+(p==1?0:1));auto node=std::make_unique<BinaryExpr>();node->op=op.lexeme;node->left=std::move(left);node->right=std::move(right);left=std::move(node);}
 return left;
}
ExprPtr Parser::parsePrefix(){
 Token t=advance();
 if(t.kind==TokenKind::Integer||t.kind==TokenKind::Float||t.kind==TokenKind::String||t.kind==TokenKind::KwTrue||t.kind==TokenKind::KwFalse){auto e=std::make_unique<LiteralExpr>();e->kind=t.kind==TokenKind::Integer?LiteralExpr::Kind::Integer:t.kind==TokenKind::Float?LiteralExpr::Kind::Float:t.kind==TokenKind::String?LiteralExpr::Kind::String:LiteralExpr::Kind::Boolean;e->value=t.lexeme;return e;}
 if(t.kind==TokenKind::Identifier||t.kind==TokenKind::KwSelf){auto e=std::make_unique<NameExpr>();e->name=t.lexeme;return e;}
 if(t.kind==TokenKind::Minus||t.kind==TokenKind::Bang||t.kind==TokenKind::Star||t.kind==TokenKind::Ampersand){auto e=std::make_unique<UnaryExpr>();e->op=t.lexeme;e->operand=parseExpression(8);return e;}
 if(t.kind==TokenKind::LeftParen){auto e=parseExpression();consume(TokenKind::RightParen,"expected ')' after expression");return e;}
 if(t.kind==TokenKind::LeftBracket){auto e=std::make_unique<ArrayLiteralExpr>();if(!check(TokenKind::RightBracket))do{e->elements.push_back(parseExpression());}while(match(TokenKind::Comma)&&!check(TokenKind::RightBracket));consume(TokenKind::RightBracket,"expected ']' after array elements");return e;}
 report(t,"expected expression");auto e=std::make_unique<NameExpr>();e->name="<error>";return e;
}
ExprPtr Parser::parsePostfix(ExprPtr e){
 for(;;){
  if(match(TokenKind::LeftParen)){auto call=std::make_unique<CallExpr>();call->callee=std::move(e);if(!check(TokenKind::RightParen))do{call->arguments.push_back(parseExpression());}while(match(TokenKind::Comma));consume(TokenKind::RightParen,"expected ')' after arguments");e=std::move(call);continue;}
  if(match(TokenKind::Dot)){auto m=std::make_unique<MemberExpr>();m->object=std::move(e);if(check(TokenKind::Identifier))m->member=advance().lexeme;else report(peek(),"expected member name after '.'");e=std::move(m);continue;}
  if(check(TokenKind::LeftBrace) && dynamic_cast<NameExpr*>(e.get()) && peek(1).kind==TokenKind::Identifier && peek(2).kind==TokenKind::Colon){
   auto* name=static_cast<NameExpr*>(e.get());auto init=std::make_unique<StructInitExpr>();init->typeName=name->name;advance();
   do{StructFieldInit field;if(check(TokenKind::Identifier))field.name=advance().lexeme;else report(peek(),"expected struct field name");consume(TokenKind::Colon,"expected ':' after struct field");field.value=parseExpression();init->fields.push_back(std::move(field));}while(match(TokenKind::Comma));
   consume(TokenKind::RightBrace,"expected '}' after struct initializer");e=std::move(init);continue;
  }
  if(match(TokenKind::LeftBracket)){auto idx=std::make_unique<IndexExpr>();idx->object=std::move(e);idx->index=parseExpression();consume(TokenKind::RightBracket,"expected ']' after index");e=std::move(idx);continue;}
  break;
 }return e;
}
}
