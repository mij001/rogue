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
