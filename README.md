# 🧮 CLI Calculator with Expression Parsing

<p align="center">
  <img src="https://img.shields.io/badge/language-C-555555.svg?style=for-the-badge&logo=c&logoColor=white" alt="Language: C">
  <img src="https://img.shields.io/badge/license-MIT-2ea44f.svg?style=for-the-badge" alt="License: MIT">
  <img src="https://img.shields.io/badge/build-gcc%20%7C%20clang-1f425f.svg?style=for-the-badge" alt="Build: gcc | clang">
</p>

<p align="center">
  A tiny, dependency-free command-line calculator written in C that parses and
  evaluates infix arithmetic expressions with correct operator precedence and parentheses.
</p>

---

## ✨ Features

- 📐 **Infix expression parsing** — write math the way you think (`3 + 4 * 2`)
- 🔢 **Operator precedence** — `*` and `/` bind tighter than `+` and `-`
- 🧩 **Parentheses** for explicit grouping `(1 + 2) * 3`
- ➖ **Unary minus** support (`-5 + 3`)
- 🛡️ **Error handling** — detects division by zero, missing parentheses, and stray characters
- 💬 **Interactive REPL** — type expressions one after another, quit anytime
- 🪶 **Zero dependencies** — just the C standard library

## 📦 Build

There is no `Makefile` — the project compiles as a single file with any C compiler:

```bash
# Using GCC
gcc -O2 -o calculator main.c

# Or using Clang
clang -O2 -o calculator main.c
```

> Requires a C99 (or later) compliant compiler and the standard C library.

## 🚀 Usage

Run the binary and you'll be dropped into an interactive prompt. Type an
expression and press <kbd>Enter</kbd>. Type `quit` (or <kbd>Ctrl</kbd>+<kbd>D</kbd>)
to exit.

```bash
$ ./calculator
Simple Calculator (type 'quit' to exit)
> 3 + 4 * 2
= 11
> (1 + 2) * (3 - 4) / 2
= -1.5
> -5 + 3
= -2
> quit
```

| Input            | Result | Notes                              |
| ---------------- | ------ | ---------------------------------- |
| `3 + 4 * 2`      | `11`   | Precedence applied                 |
| `(1 + 2) * (3 - 4) / 2` | `-1.5` | Parentheses + division by `2` |
| `-5 + 3`         | `-2`   | Unary minus                        |
| `10 / 0`         | —      | Prints `Division by zero` and exits |

## 🧠 How It Works

The calculator implements a classic **recursive-descent parser** built around
three grammar rules, mirroring the standard arithmetic precedence hierarchy:

```
expression → term   ( ( '+' | '-' ) term )*
term       → factor ( ( '*' | '/' ) factor )*
factor     → number | '-' factor | '(' expression ')'
```

- **Lexer** (`get_next_token`) scans the input string and produces tokens
  (`TOK_NUM`, `TOK_OP_*`, parentheses, `TOK_END`, `TOK_ERROR`).
- **Lookahead** (`peek_token` / `next_token`) lets the parser decide which rule
  to apply without consuming tokens prematurely.
- **Parser** (`parse_expression`, `parse_term`, `parse_factor`) evaluates each
  level of precedence recursively, returning a `double`.

This structure makes the precedence rules obvious and easy to extend (e.g. adding
a power operator would simply introduce a new `parse_power` level above `parse_factor`).

## ⚠️ Supported Grammar

| Symbol | Meaning            |
| ------ | ------------------ |
| `+`    | Addition           |
| `-`    | Subtraction / unary negation |
| `*`    | Multiplication     |
| `/`    | Division           |
| `()`   | Grouping           |
| digits / `.` | Numeric literals (e.g. `3`, `2.5`, `.5`) |

## 🤝 Contributing

1. Fork the repository and create a topic branch.
2. Keep changes focused and document new behavior.
3. Open a pull request with clear examples or tests.

## 📄 License

This project is licensed under the **MIT License** — see the [`LICENSE`](LICENSE) file for details.

## 🙏 Acknowledgements

Inspired by classic recursive-descent expression-parsing algorithms and
educational compiler examples.
