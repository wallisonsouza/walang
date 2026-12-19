#pragma once
#include <cstddef>
#include <string>
namespace walang { struct SourceLocation { std::size_t offset=0,line=1,column=1; }; struct SourceSpan { SourceLocation begin{},end{}; }; struct SourceFile { std::string path,text; }; }