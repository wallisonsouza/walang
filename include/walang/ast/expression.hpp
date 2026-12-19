#pragma once
#include "walang/ast/type.hpp"
#include <memory>
#include <string>
#include <vector>
namespace walang::ast { struct Expression{SourceSpan span{};virtual ~Expression()=default;};using ExprPtr=std::unique_ptr<Expression>;struct LiteralExpr final:Expression{enum class Kind{Integer,Float,String,Boolean};Kind kind;std::string value;};struct NameExpr final:Expression{std::string name;};struct UnaryExpr final:Expression{std::string op;ExprPtr operand;};struct BinaryExpr final:Expression{std::string op;ExprPtr left,right;};struct CallExpr final:Expression{ExprPtr callee;std::vector<ExprPtr> arguments;};struct MemberExpr final:Expression{ExprPtr object;std::string member;};struct IndexExpr final:Expression{ExprPtr object,index;};struct ArrayLiteralExpr final:Expression{std::vector<ExprPtr> elements;};struct StructFieldInit{std::string name;ExprPtr value;};struct StructInitExpr final:Expression{std::string typeName;std::vector<StructFieldInit> fields;};}