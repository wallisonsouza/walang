# Walang

Walang is an experimental, statically typed systems programming language inspired by C, with a modern minimal declaration syntax.

## Current prototype

The C++23 front-end includes:

- Lexer for identifiers, numeric and string literals, comments, keywords and punctuation.
- Dotted module declarations such as `module game.graph` and `module math.other`.
- Dotted imports such as `import math.vector` and optional aliases with `as`.
- A module path represented as individual segments in the AST, alongside its canonical dotted name.
- Named `struct`, `enum`, `trait`, function and type-alias declarations.
- Explicit module exports with the `export` declaration modifier; declarations are module-private by default.
- Inherent implementations (`Type: impl`) and trait implementations (`Type: impl Trait`).
- Generic parameters and simple trait bounds (`Pair<T, U>`, `T: Comparable`).\n- Generic type spellings for containers, pointers and references (`Array<T>`, `Ptr<T>`, `Ref<T>`), plus array literals and indexing (`[1, 2]`, `values[0]`).
- Function signatures, parameters, `self`, `mut self`, return types and function bodies.
- Statements and expressions, including bindings, conditionals, loops, calls, member access and operators.
- Line and column diagnostics.

A source file may contain at most one module declaration and may contain multiple imports. Import paths and aliases are parsed and retained in the AST; cross-file module discovery, loading, name resolution and linking are not implemented yet.

This is a compiler front-end prototype, not yet a complete native compiler. Semantic analysis, full type checking, ownership checking, IR, code generation and executable linking remain future milestones.

## Build

```sh
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Check a source file

```sh
./build/walang examples/player.wal
```

## Syntax example

```walang
module game.player

import math.vector

export Player: struct {
    health: i32
}

Movable: trait {
    move: fn(mut self, amount: i32)
}

Player: impl Movable {
    move: fn(mut self, amount: i32) {
        self.health -= amount
    }
}

Pair<T, U>: struct {
    first: T
    second: U
}

export main: fn() {
    let mut player = Player { health: 100 }
    player.move(10)
}
```

See [docs/syntax.md](docs/syntax.md) for the current syntax specification and design decisions.
