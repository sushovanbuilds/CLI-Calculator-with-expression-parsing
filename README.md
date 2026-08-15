# CLI Calculator with Expression Parsing

[![License: MIT](https://img.shields.io/badge/license-MIT-green.svg)](LICENSE) [![Language: C](https://img.shields.io/badge/language-C-blue.svg)]

A small, portable command-line calculator written in C that parses and evaluates infix arithmetic expressions with operator precedence and parentheses.

Key features
- Infix expression parsing (supports +, -, *, /, ^)
- Operator precedence and associativity
- Parentheses for grouping
- Small, dependency-free C implementation suitable for learning and embedding

Prerequisites
- gcc or clang
- make

Build

  make

Usage

  ./calculator "2*(3+4)/7"

Examples

  # Evaluate a simple expression
  ./calculator "3 + 4 * 2"

  # Use parentheses
  ./calculator "(1 + 2) * (3 - 4) / 2"

Contributing
- Fork the repository, create a topic branch, and open a pull request with clear tests or examples.
- Keep changes focused and documented.

License
This project is licensed under the MIT License — see the LICENSE file for details.

Author
- sushovanbuilds

Acknowledgements
- Inspired by classic expression-parsing algorithms and educational examples.
