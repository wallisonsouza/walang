#pragma once
#include "walang/source/source_location.hpp"
#include <string>
#include <vector>
namespace walang { enum class Severity{Error,Warning}; struct Diagnostic{Severity severity=Severity::Error;SourceLocation location{};std::string message;};using Diagnostics=std::vector<Diagnostic>; }