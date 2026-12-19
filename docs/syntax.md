# Walang syntax

This document records the current syntax decisions for the language prototype.

## Files and modules

A module declaration uses a dotted path:

```walang
module game.graph
```

Other valid examples include:

```walang
module main
module math
module math.other
module game.render.graph
```

Each source file may declare at most one module. The parser stores both the canonical dotted name (for example, `game.graph`) and the individual path segments (`["game", "graph"]`) in the AST.

A module declaration identifies the module that owns the file. Imports are declared with `import` and use the same dotted path notation. An optional `as` alias can provide a local name. Imports are parsed and stored in the AST; resolving them to source files is a later compiler phase.

There is no per-file language edition declaration.

## Imports

Use `import` to refer to another module:

```walang
module game.player

import math.vector
import math.geometry as geometry
```

The imported path is dotted and may have any number of segments. `as` is optional; when present, it records a local alias for the imported module. Multiple imports are allowed. Imports are currently syntax-only: the compiler front-end records their paths and aliases but does not yet load files, resolve symbols or enforce visibility.

## Bindings

```walang
let title: string = "Walang"
let count = 10
let mut health: i32 = 100
```

- `let` declares an immutable binding.
- `let mut` declares a mutable binding.
- A type annotation may be omitted when inference can determine the type.

A method taking `mut self` requires a mutable receiver binding, so a caller uses `let mut player = ...` before invoking it.

## Declarations

All named declarations use the `name: kind` shape:

```walang
Player: struct {
    health: i32
}

State: enum {
    Ready
    Running
    Failed
}

Drawable: trait {
    draw: fn(self)
}

sum: fn(a: i32, b: i32) -> i32 {
    a + b
}

UserId: type = u64
```

## Visibility and exports

Declarations are private to their module by default. Prefix a top-level declaration with `export` to make it available to other modules:

```walang
module game.player

export Player: struct {
    health: i32
}

Player: impl {
    damage: fn(mut self, amount: i32) {
        self.health -= amount
    }
}

export create_player: fn() -> Player {
    return Player { health: 100 }
}
```

`export` applies to named declarations (`struct`, `enum`, `trait`, functions, implementations and type aliases). It is not a member-level access modifier: fields and methods do not independently declare visibility. Declarations without `export` remain accessible only within their defining module. The parser records this flag in the AST; cross-module visibility enforcement will be implemented with module and name resolution.

## Implementations

Inherent methods:

```walang
Player: impl {
    damage: fn(mut self, amount: i32) {
        self.health -= amount
    }
}
```

Trait contract and implementation:

```walang
Movable: trait {
    move: fn(mut self, amount: i32)
}

Player: impl Movable {
    move: fn(mut self, amount: i32) {
        self.health -= amount
    }
}
```

Trait methods without a body are required methods. A trait may later support default method bodies.

## Generics

Generic parameters are attached to the declared name, consistently across structs, enums, traits and functions:

```walang
Pair<T, U>: struct {
    first: T
    second: U
}

Option<T>: enum {
    Some(T)
    None
}

identity<T>: fn(value: T) -> T {
    value
}

Comparable: trait {
    compare: fn(self, other: Self) -> i32
}

max<T: Comparable>: fn(a: T, b: T) -> T {
    if a.compare(b) > 0 { a } else { b }
}
```

Bounds can be combined with `+`, for example `T: Copy + Comparable`.

## Mutability and receivers

- `self`: read-only receiver.
- `mut self`: mutable receiver.
- `&self`: shared reference receiver.
- `&mut self`: mutable reference receiver.

The exact ownership and borrowing rules are not implemented yet; these spellings are the intended surface syntax.

## Current implementation boundary

The C++23 executable tokenizes source files and parses declarations, generic parameter lists, types, function signatures, statements and expressions into an AST. Module paths and import paths/aliases are syntactically parsed and retained in the AST. Cross-file module loading, import resolution, name resolution, type checking, ownership analysis, IR and machine-code generation are not implemented yet.

## Built-in generic type forms and array literals

Container, pointer and reference types use the same generic type syntax:

```walang
let numbers: Array<i32> = [10, 20, 30]
let names: Array<string> = ["Alice", "Bob"]
let matrix: Array<Array<i32>> = [[1, 2], [3, 4]]

let pointer: Ptr<i32>
let reference: Ref<i32>
```

The compiler treats `Array<T>`, `Ptr<T>` and `Ref<T>` as generic type spellings in the type syntax. Their runtime representation and semantic rules are not implemented yet. `Option<T>` and `Result<T, E>` can follow the same generic convention.

Square brackets are used for array literals and indexing expressions:

```walang
let values: Array<i32> = [10, 20, 30]
let first = values[0]
let nested: Array<Array<i32>> = [[1, 2], [3, 4]]
let item = nested[1][0]
```

Empty array literals are valid when their element type can be obtained from an explicit annotation or later type inference. Array literals are parsed into a dedicated AST node; indexing remains a postfix expression. There is no separate `[]T` type syntax.
