#pragma once
#include "walang/source/source_location.hpp"
#include <memory>
#include <string>
#include <vector>
namespace walang::ast { struct TypeSyntax{SourceSpan span{};std::string name;bool pointer=false,reference=false,mutableReference=false;std::vector<std::unique_ptr<TypeSyntax>> arguments;};struct GenericParameter{std::string name;SourceSpan span{};std::vector<std::string> bounds;};}