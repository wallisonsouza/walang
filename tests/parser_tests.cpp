#include "walang/lexer/lexer.hpp"
#include "walang/parser/parser.hpp"
#include <cassert>
#include <string>
int main(){
 const std::string source=R"(module game.graph
import math.vector
import math.geometry as geometry
Box<T>: struct { value: T }
sum: fn(a: i32, b: i32) -> i32 {
 let result = a + b * 2
 if result > 0 { return result }
 return 0
}
)";
 walang::Lexer lexer(source);auto tokens=lexer.tokenize();assert(lexer.diagnostics().empty());
 walang::Parser parser(std::move(tokens));auto module=parser.parse();assert(module);assert(module->declarations.size()==2);
 assert(module->name=="game.graph");assert(module->path.size()==2);
 assert(module->path[0]=="game");assert(module->path[1]=="graph");
 assert(module->imports.size()==2);
 assert(module->imports[0].name=="math.vector");assert(module->imports[0].alias.empty());
 assert(module->imports[1].name=="math.geometry");assert(module->imports[1].alias=="geometry");
 const std::string implementations=R"(Player: impl {
 damage: fn(mut self, amount: i32) { self.health -= amount }
}
Player: impl Damageable {
 damage: fn(mut self, amount: i32) { self.health -= amount }
}
main: fn() { let mut player = Player { health: 100 }; player.damage(10) }
)";
 walang::Lexer implLexer(implementations);auto implTokens=implLexer.tokenize();assert(implLexer.diagnostics().empty());
 walang::Parser implParser(std::move(implTokens));auto implModule=implParser.parse();assert(implModule);assert(implModule->declarations.size()==3);
 auto* inherent=dynamic_cast<walang::ast::ImplDecl*>(implModule->declarations[0].get());assert(inherent);assert(inherent->kind==walang::ast::Declaration::Kind::InherentImpl);assert(!inherent->trait);
 auto* traitImpl=dynamic_cast<walang::ast::ImplDecl*>(implModule->declarations[1].get());assert(traitImpl);assert(traitImpl->kind==walang::ast::Declaration::Kind::TraitImpl);assert(traitImpl->trait&&traitImpl->trait->name=="Damageable");
 auto* mainDecl=dynamic_cast<walang::ast::FunctionDeclaration*>(implModule->declarations[2].get());assert(mainDecl);
 auto* binding=dynamic_cast<walang::ast::BindingStmt*>(mainDecl->function.body->statements[0].get());assert(binding&&binding->mutableBinding);

 const std::string visibility=R"(export Player: struct { health: i32 }
hidden: fn() {}
export make_player: fn() -> Player { Player { health: 100 } }
)";
 walang::Lexer visibilityLexer(visibility);auto visibilityTokens=visibilityLexer.tokenize();assert(visibilityLexer.diagnostics().empty());
 walang::Parser visibilityParser(std::move(visibilityTokens));auto visibilityModule=visibilityParser.parse();assert(visibilityModule);assert(visibilityModule->declarations.size()==3);
 assert(visibilityModule->declarations[0]->exported);
 assert(!visibilityModule->declarations[1]->exported);
 assert(visibilityModule->declarations[2]->exported);
 const std::string nested=R"(module math.other
import game.graph
Vector: struct { x: f32, y: f32 }
)";
 walang::Lexer nestedLexer(nested);auto nestedTokens=nestedLexer.tokenize();assert(nestedLexer.diagnostics().empty());
 walang::Parser nestedParser(std::move(nestedTokens));auto nestedModule=nestedParser.parse();assert(nestedModule);
 assert(nestedModule->name=="math.other");assert(nestedModule->path.size()==2);
 assert(nestedModule->imports.size()==1);assert(nestedModule->imports[0].name=="game.graph");
 assert(nestedModule->declarations.size()==1);
 const std::string noEdition=R"(module main
main: fn() {}
)";
 walang::Lexer plainLexer(noEdition);auto plainTokens=plainLexer.tokenize();assert(plainLexer.diagnostics().empty());
 walang::Parser plainParser(std::move(plainTokens));assert(plainParser.parse());
 const std::string arrays=R"(main: fn() {
 let numbers: Array<i32> = [10, 20, 30]
 let empty: Array<string> = []
 let matrix: Array<Array<i32>> = [[1, 2], [3, 4]]
 let pointer: Ptr<i32>
 let reference: Ref<i32>
 let first = numbers[0]
 let value = matrix[1][0]
}
)";
 walang::Lexer arrayLexer(arrays);auto arrayTokens=arrayLexer.tokenize();assert(arrayLexer.diagnostics().empty());
 walang::Parser arrayParser(std::move(arrayTokens));auto arrayModule=arrayParser.parse();assert(arrayModule);assert(arrayModule->declarations.size()==1);
 auto* arrayMain=dynamic_cast<walang::ast::FunctionDeclaration*>(arrayModule->declarations[0].get());assert(arrayMain);
 auto* numberBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[0].get());assert(numberBinding&&numberBinding->type&&numberBinding->type->name=="Array"&&numberBinding->type->arguments.size()==1&&numberBinding->type->arguments[0]->name=="i32");
 auto* arrayInit=dynamic_cast<walang::ast::ArrayLiteralExpr*>(numberBinding->initializer.get());assert(arrayInit&&arrayInit->elements.size()==3);
 auto* emptyBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[1].get());assert(emptyBinding&&dynamic_cast<walang::ast::ArrayLiteralExpr*>(emptyBinding->initializer.get()));
 auto* matrixBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[2].get());assert(matrixBinding&&matrixBinding->type->name=="Array"&&matrixBinding->type->arguments[0]->name=="Array");
 auto* matrixInit=dynamic_cast<walang::ast::ArrayLiteralExpr*>(matrixBinding->initializer.get());assert(matrixInit&&matrixInit->elements.size()==2&&dynamic_cast<walang::ast::ArrayLiteralExpr*>(matrixInit->elements[0].get()));
 auto* pointerBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[3].get());assert(pointerBinding&&pointerBinding->type->name=="Ptr");
 auto* referenceBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[4].get());assert(referenceBinding&&referenceBinding->type->name=="Ref");
 auto* indexBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[5].get());assert(indexBinding&&dynamic_cast<walang::ast::IndexExpr*>(indexBinding->initializer.get()));\n auto* nestedIndexBinding=dynamic_cast<walang::ast::BindingStmt*>(arrayMain->function.body->statements[6].get());assert(nestedIndexBinding&&dynamic_cast<walang::ast::IndexExpr*>(nestedIndexBinding->initializer.get()));
 const std::string invalid=R"(module game.
)";
 walang::Lexer invalidLexer(invalid);auto invalidTokens=invalidLexer.tokenize();
 walang::Parser invalidParser(std::move(invalidTokens));assert(!invalidParser.parse());
 const std::string invalidImport=R"(module app
import game.
)";
 walang::Lexer badImportLexer(invalidImport);auto badImportTokens=badImportLexer.tokenize();
 walang::Parser badImportParser(std::move(badImportTokens));assert(!badImportParser.parse());
}
