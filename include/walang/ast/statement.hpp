#pragma once
#include "walang/ast/expression.hpp"
#include <memory>
#include <string>
#include <vector>
namespace walang::ast {struct Statement{SourceSpan span{};virtual ~Statement()=default;};using StmtPtr=std::unique_ptr<Statement>;struct BlockStmt final:Statement{std::vector<StmtPtr> statements;};struct BindingStmt final:Statement{bool mutableBinding=false;std::string name;std::unique_ptr<TypeSyntax> type;ExprPtr initializer;};struct ExprStmt final:Statement{ExprPtr expression;};struct ReturnStmt final:Statement{ExprPtr value;};struct IfStmt final:Statement{ExprPtr condition;std::unique_ptr<BlockStmt> thenBlock;StmtPtr elseBranch;};struct WhileStmt final:Statement{ExprPtr condition;std::unique_ptr<BlockStmt> body;};struct ForStmt final:Statement{std::string variable;ExprPtr iterable;std::unique_ptr<BlockStmt> body;};struct LoopStmt final:Statement{std::unique_ptr<BlockStmt> body;};struct JumpStmt final:Statement{bool isBreak=true;};}