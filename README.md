# rogue

Small compiled language. A companion to the Dragon Book, so the compiler is
split the way the book splits it:

| phase             | file            |
|-------------------|-----------------|
| lexical analysis  | `src/lex.cpp`   |
| syntax analysis   | `src/parse.cpp` |
| semantic analysis | `src/check.cpp` |
| code generation   | `src/gen.cpp`   |

C++ compiler, emits x86-64 assembly and hands it to `as` and `ld`. No libc:
`say` is a write syscall, `alloc` is mmap, `free` is munmap, leaving is exit.

## Build and run

```
make build
./bin/rogue examples/sieve.rg
./examples/sieve
```

## The language

Indentation blocks, `#` comments, its own words.

| rogue | the usual |
|-------|-----------|
| `fn` | function |
| `let` / `var` | fixed / movable binding |
| `give` | return |
| `say` | print |
| `when` / `orwhen` / `otherwise` | if / else if / else |
| `loop` / `walk i over (a, b)` | while / for |
| `yes` / `no` | true / false |
| `defer` | run it on the way out |

Three types, `int` `bool` `ptr`. Every binding says which, and nothing converts
on its own. The semantic pass refuses bool into int, writing to a `let`, the
wrong number of args, and comparing across types.

```
fn total(n: int) -> int:
    var buf: ptr = alloc(n)
    defer free(buf, n)
    walk i over (n):
        buf[i] = i
    var t: int = 0
    walk i over (n):
        t = t + buf[i]
    give t
```

## Examples and tests

`examples/` has fizzbuzz, fib, collatz and a sieve. Collatz is the Turing
completeness one, a loop nothing bounds.

`make test` runs 31 cases, 9 of them programs it is supposed to reject.

## Not there yet

Strings, arrays as a real type, structs, more than one int width, and scopes
narrower than a function.
