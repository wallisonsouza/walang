# Walang syntax (edition 2026)

This document records the syntax decisions made for the first language prototype.

## File and module

```walang
edition = "2026"
module main
```

An edition declaration is optional and appears at the top of a source file. A file has at most one edition and one module declaration.

## Bindings

```walang
let title: string = "Walang"
let count = 10
var health: i32 = 100
```

- `let` declares an immutable binding.
- `var` declares a mutable binding.
- A type annotation may be omitted when inference can determine the type.

A method taking `mut self` requires a mutable receiver binding, so a caller uses `var player = ...` before invoking it.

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

## Implementations

Inherent methods:

```walang
impl Player {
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

The current C++23 executable tokenizes source files and validates declaration-level syntax, generic parameter lists, types, function signatures and balanced function bodies. It does not yet parse statements or expressions inside function bodies, build a persistent AST, resolve names, check types or generate machine code. Those are subsequent compiler milestones.
