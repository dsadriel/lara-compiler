# LARA Compiler — INF01083

> **Language:** English | [Português (BR)](README.pt-br.md)

Complete implementation of a compiler for the **LARA** language, developed across 4 stages for the **INF01083 — Programming Languages II / Compilers** course (INF/UFRGS — 2026/2), taught by Prof. Leandro Krug Wives (adapted from Prof. Nicolas Maillard).

```text
LARA Source (.lc) → Frontend (Flex/Bison) → AST → TAC → Optimization (-O) → x86-64 Assembly → ELF Binary (GCC)
```

---

## About the LARA Language

LARA is an educational subset of C with syntactic variations for declarations, functions, and assignments:

| Construct | Standard C | LARA |
| :--- | :--- | :--- |
| Variable declaration | `int x = 5;` | `let x := 5;` |
| Array declaration | `int v[10];` | `array 10 of int v;` |
| Function definition | `int f(int a) { }` | `fun int f(int a) { }` |
| Assignment | `x = expr;` | `x := expr;` |
| Input / Output | `scanf` / `printf` | `read x;` / `print expr;` |

Example in LARA:

```c
fun int fatorial(int n) {
    if (n <= 1) {
        return 1 ;
    } else {
        let r := fatorial(n - 1) ;
        return n * r ;
    }
}

fun void main() {
    let f := fatorial(5) ;
    print f ;
}
```

---

## Repository Structure

```text
lara-compiler/
├── especificacao_projeto.pdf   # General project specification
├── etapa1/                     # Frontend: scanner (Flex), parser (Bison), and AST
├── etapa2/                     # Symbol table and initial TAC generation
├── etapa3/                     # Full TAC: control flow and back-patching
└── etapa4/                     # x86-64 Assembly backend (System V ABI) and optimizations
```

Each `etapaN/` directory contains its own `Makefile`, `README.md`, documentation in `doc/`, source code in `src/`, and test suite in `tests/`.

---

## Implemented Stages

### Stage 1 — Frontend (`etapa1/`)
- Lexical analysis with **Flex** (`scanner.l`) and syntax analysis with **Bison** (`parser.y`).
- Construction and printing of the Abstract Syntax Tree (**AST**).

### Stage 2 — Three-Address Code (`etapa2/`)
- Symbol table with global/local scopes and frame offset calculation.
- Initial intermediate code generation (**TAC**) for expressions, assignments, variables, and arrays.

### Stage 3 — Control Flow & Back-Patching (`etapa3/`)
- Full TAC generation for conditional branches (`if`/`else`), loops (`while`, `for`), and function calls.
- Short-circuit boolean evaluation (`&&`, `||`, `!`) using **back-patching** (`backpatch.c`).

### Stage 4 — x86-64 Backend & Optimizations (`etapa4/`)
- Translation from TAC to **GNU/AT&T Linux x86-64 Assembly** (`asmgen.c`):
  - Arithmetic operations (`+`, `-`, `*`, `/`, `%`, unary negation).
  - Relational operators (`<`, `>`, `<=`, `>=`, `==`, `!=`) using `cmpq`, `setcc`, and `movzbq`.
  - **System V AMD64 ABI** calling convention (`%rdi`, `%rsi`, `%rdx`, `%rcx`, `%r8`, `%r9`, stack overflow arguments, and return value in `%rax`).
- Local optimization over the Control Flow Graph (`optim.c`):
  - **Constant folding** over basic blocks (`bb_const_fold`), safely skipping division/modulo by zero.

---

## Prerequisites

- `gcc`
- `flex`
- `bison`
- `make`
- **Linux x86-64** to assemble and run Stage 4 binaries (on macOS/ARM, you can use Docker with `--platform linux/amd64`).

---

## Building and Running (Full Compiler — Stage 4)

```bash
cd etapa4
make
```

### Compile and execute a LARA program

```bash
# Generate x86-64 Assembly
./lara < tests/valid/06_fatorial.lc > program.s

# Assemble and link with GCC (Linux x86-64)
gcc program.s -o program -no-pie -z noexecstack

# Execute
./program
```

### Useful compiler flags

```bash
./lara -tac < program.lc        # Print intermediate code (TAC)
./lara -O < program.lc          # Enable local optimizations (constant folding)
./lara -O -tac < program.lc     # Inspect optimized TAC
./lara -cfg < program.lc        # Print the Control Flow Graph (CFG)
```

---

## Running Tests

For any stage (`etapa1` through `etapa4`):

```bash
make -C etapa4 test
```

### Running x86-64 execution tests via Docker

To build, assemble, and execute Stage 4 Linux x86-64 ELF binaries on macOS:

```bash
docker run --rm --platform linux/amd64 -v "$(pwd):/work" -w /work/etapa4 ubuntu:22.04 \
  bash -c "apt-get update -qq && apt-get install -y -qq gcc flex bison make >/dev/null && make clean && make test"
```
