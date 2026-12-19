# Walang

Walang is an experimental, statically typed systems programming language inspired by C, with a modern minimal declaration syntax.

## Current prototype

The initial C++23 front-end milestone includes:

- Lexer for identifiers, numeric and string literals, comments, keywords and punctuation.
- Parser for `edition` and `module` declarations.
- Named `struct`, `enum`, `trait`, function and type-alias declarations.
- Inherent implementations (`impl Type`) and trait implementations (`Type: impl Trait`).
- Generic parameters and simple trait bounds (`Pair<T, U>`, `T: Comparable`).
- Function signatures, parameters, `self`, `mut self`, return types and balanced function bodies.
- Line and column diagnostics.

This is a syntax-checking prototype, not yet a complete compiler. Function bodies are currently skipped as balanced blocks; expression parsing, AST construction, name resolution, type checking, code generation and execution remain future milestones.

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
edition = "2026"

module main

Player: struct {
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

main: fn() {
    let player = Player { health: 100 }
    player.move(10)
}
```

See [docs/syntax.md](docs/syntax.md) for the current syntax specification and design decisions.\n\n## Syntax direction

- Declarations use `name: type`.
- Variables use `let` (immutable) and `var` (mutable).
- Functions use `name: fn(...)`.
- Generic parameters are attached to the declared name.
- Function return types use `-> Type`.
