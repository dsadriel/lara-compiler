# Compilador LARA — INF01083

> **Idioma:** [English](README.md) | Português (BR)

Implementação completa de um compilador para a linguagem **LARA**, desenvolvida ao longo de 4 etapas na disciplina **INF01083 — Linguagens de Programação II / Compiladores** (INF/UFRGS — 2026/2), ministrada pelo Prof. Leandro Krug Wives (adaptado de Prof. Nicolas Maillard).

```text
Código LARA (.lc) → Frontend (Flex/Bison) → AST → TAC → Otimização (-O) → Assembly x86-64 → Binário ELF (GCC)
```

---

## Sobre a Linguagem LARA

LARA é um subconjunto didático de C com variações sintáticas para declarações, funções e atribuições:

| Construção | C padrão | LARA |
| :--- | :--- | :--- |
| Declaração de variável | `int x = 5;` | `let x := 5;` |
| Declaração de array | `int v[10];` | `array 10 of int v;` |
| Definição de função | `int f(int a) { }` | `fun int f(int a) { }` |
| Atribuição | `x = expr;` | `x := expr;` |
| Entrada / Saída | `scanf` / `printf` | `read x;` / `print expr;` |

Exemplo em LARA:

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

## Estrutura do Repositório

```text
lara-compiler/
├── especificacao_projeto.pdf   # Especificação geral do trabalho
├── etapa1/                     # Frontend: scanner (Flex), parser (Bison) e AST
├── etapa2/                     # Tabela de símbolos e geração inicial de TAC
├── etapa3/                     # TAC completo: controle de fluxo e back-patching
└── etapa4/                     # Backend Assembly x86-64 (System V ABI) e otimizações
```

Cada diretório `etapaN/` contém seu próprio `Makefile`, `README.md`, documentação em `doc/`, código-fonte em `src/` e suíte de testes em `tests/`.

---

## Etapas Implementadas

### Etapa 1 — Frontend (`etapa1/`)
- Análise léxica em **Flex** (`scanner.l`) e análise sintática em **Bison** (`parser.y`).
- Construção e impressão da Árvore Sintática Abstrata (**AST**).

### Etapa 2 — Código de Três Endereços (`etapa2/`)
- Tabela de símbolos com escopos global e local e cálculo de offsets.
- Geração inicial de código intermediário (**TAC**) para expressões, atribuições, variáveis e arrays.

### Etapa 3 — Controle de Fluxo e Back-Patching (`etapa3/`)
- Geração completa de TAC para desvios condicionais (`if`/`else`), laços (`while`, `for`) e chamadas de função.
- Avaliação booleana com curto-circuito (`&&`, `||`, `!`) usando **back-patching** (`backpatch.c`).

### Etapa 4 — Backend x86-64 e Otimizações (`etapa4/`)
- Tradução de TAC para **Assembly GNU/AT&T Linux x86-64** (`asmgen.c`):
  - Operações aritméticas (`+`, `-`, `*`, `/`, `%`, negação).
  - Operadores relacionais (`<`, `>`, `<=`, `>=`, `==`, `!=`) com `cmpq`, `setcc` e `movzbq`.
  - Convenção de chamadas **System V AMD64 ABI** (`%rdi`, `%rsi`, `%rdx`, `%rcx`, `%r8`, `%r9`, argumentos excedentes na pilha e retorno em `%rax`).
- Otimização local sobre o Grafo de Fluxo de Controle (`optim.c`):
  - **Dobragem de constantes** (*constant folding*) em blocos básicos (`bb_const_fold`), com tratamento seguro contra divisão/módulo por zero.

---

## Pré-requisitos

- `gcc`
- `flex`
- `bison`
- `make`
- **Linux x86-64** para montagem e execução dos binários gerados na Etapa 4 (no macOS/ARM é possível usar Docker com `--platform linux/amd64`).

---

## Como Compilar e Usar (Compilador Completo — Etapa 4)

```bash
cd etapa4
make
```

### Compilar e executar um programa LARA

```bash
# Gerar Assembly x86-64
./lara < tests/valid/06_fatorial.lc > programa.s

# Montar e linkar com GCC (Linux x86-64)
gcc programa.s -o programa -no-pie -z noexecstack

# Executar
./programa
```

### Flags úteis do compilador

```bash
./lara -tac < programa.lc        # Imprime o código intermediário (TAC)
./lara -O < programa.lc          # Ativa otimizações locais (constant folding)
./lara -O -tac < programa.lc     # Inspeciona o TAC já otimizado
./lara -cfg < programa.lc        # Imprime o Grafo de Fluxo de Controle (CFG)
```

---

## Como Rodar os Testes

Em qualquer etapa (`etapa1` a `etapa4`):

```bash
make -C etapa4 test
```

### Executando os testes x86-64 via Docker

Para compilar, montar e executar os binários ELF x86-64 da Etapa 4 a partir do macOS:

```bash
docker run --rm --platform linux/amd64 -v "$(pwd):/work" -w /work/etapa4 ubuntu:22.04 \
  bash -c "apt-get update -qq && apt-get install -y -qq gcc flex bison make >/dev/null && make clean && make test"
```
