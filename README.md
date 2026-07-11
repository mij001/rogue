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
