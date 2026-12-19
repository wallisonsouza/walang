#pragma once
#include "walang/ast/statement.hpp"
#include <memory>
#include <string>
#include <vector>
namespace walang::ast {
struct Parameter{std::string name;std::unique_ptr<TypeSyntax> type;bool isSelf=false,mutableSelf=false;SourceSpan span{};};
struct FunctionDecl{std::string name;SourceSpan span{};std::vector<GenericParameter> generics;std::vector<Parameter> parameters;std::unique_ptr<TypeSyntax> returnType;std::unique_ptr<BlockStmt> body;};
struct FieldDecl{std::string name;std::unique_ptr<TypeSyntax> type;SourceSpan span{};};
struct EnumVariant{std::string name;std::vector<std::unique_ptr<TypeSyntax>> payload;SourceSpan span{};};
struct Declaration{enum class Kind{Struct,Enum,Trait,Function,InherentImpl,TraitImpl,TypeAlias};virtual ~Declaration()=default;Kind kind;bool exported=false;std::string name;SourceSpan span{};std::vector<GenericParameter> generics;};
using DeclPtr=std::unique_ptr<Declaration>;
struct StructDecl final:Declaration{std::vector<FieldDecl> fields;};
struct EnumDecl final:Declaration{std::vector<EnumVariant> variants;};
struct TraitDecl final:Declaration{std::vector<FunctionDecl> methods;};
struct FunctionDeclaration final:Declaration{FunctionDecl function;};
struct ImplDecl final:Declaration{std::unique_ptr<TypeSyntax> target,trait;std::vector<FunctionDecl> methods;};
struct TypeAliasDecl final:Declaration{std::unique_ptr<TypeSyntax> type;};
struct Import{std::vector<std::string> path;std::string name;std::string alias;SourceSpan span{};};
struct Module{std::string name;std::vector<std::string> path;std::vector<Import> imports;std::vector<DeclPtr> declarations;};
}
