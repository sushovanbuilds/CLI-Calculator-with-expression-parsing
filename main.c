#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef enum {
    TOK_NUM, TOK_OP_ADD, TOK_OP_SUB, TOK_OP_MUL, TOK_OP_DIV,
    TOK_LPAREN, TOK_RPAREN, TOK_END, TOK_ERROR
} TokenType;

typedef struct {
    TokenType type;
    double value;
} Token;

const char *input;
int pos;
Token lookahead;
int have_lookahead = 0;

void skip_whitespace() {
    while (input[pos] == ' ') pos++;
}

Token get_next_token() {
    skip_whitespace();
    if (input[pos] == '\0') return (Token){TOK_END, 0};

    if (isdigit(input[pos]) || input[pos] == '.') {
        char *end;
        double val = strtod(&input[pos], &end);
        pos = end - input;
        return (Token){TOK_NUM, val};
    }

    switch (input[pos]) {
        case '+': pos++; return (Token){TOK_OP_ADD, 0};
        case '-': pos++; return (Token){TOK_OP_SUB, 0};
        case '*': pos++; return (Token){TOK_OP_MUL, 0};
        case '/': pos++; return (Token){TOK_OP_DIV, 0};
        case '(': pos++; return (Token){TOK_LPAREN, 0};
        case ')': pos++; return (Token){TOK_RPAREN, 0};
        default:  pos++; return (Token){TOK_ERROR, 0};
    }
}

Token peek_token() {
    if (!have_lookahead) {
        lookahead = get_next_token();
        have_lookahead = 1;
    }
    return lookahead;
}

Token next_token() {
    if (have_lookahead) {
        have_lookahead = 0;
        return lookahead;
    }
    return get_next_token();
}

double parse_expression();
double parse_term();
double parse_factor();

double parse_factor() {
    Token tok = next_token();
    if (tok.type == TOK_NUM) {
        return tok.value;
    } else if (tok.type == TOK_LPAREN) {
        double val = parse_expression();
        Token close = next_token();
        if (close.type != TOK_RPAREN) {
            fprintf(stderr, "Missing ')'\n");
            exit(1);
        }
        return val;
    } else if (tok.type == TOK_OP_SUB) {
        return -parse_factor();
    } else {
        fprintf(stderr, "Syntax error\n");
        exit(1);
    }
}

double parse_term() {
    double left = parse_factor();
    while (1) {
        Token tok = peek_token();
        if (tok.type == TOK_OP_MUL) {
            next_token();
            left *= parse_factor();
        } else if (tok.type == TOK_OP_DIV) {
            next_token();
            double right = parse_factor();
            if (right == 0) {
                fprintf(stderr, "Division by zero\n");
                exit(1);
            }
            left /= right;
        } else {
            break;
        }
    }
    return left;
}

double parse_expression() {
    double left = parse_term();
    while (1) {
        Token tok = peek_token();
        if (tok.type == TOK_OP_ADD) {
            next_token();
            left += parse_term();
        } else if (tok.type == TOK_OP_SUB) {
            next_token();
            left -= parse_term();
        } else {
            break;
        }
    }
    return left;
}

int main() {
    char line[256];
    printf("Simple Calculator (type 'quit' to exit)\n");
    while (1) {
        printf("> ");
        if (!fgets(line, sizeof(line), stdin)) break;
        line[strcspn(line, "\n")] = 0;
        if (strcmp(line, "quit") == 0) break;

        input = line;
        pos = 0;
        have_lookahead = 0;

        double result = parse_expression();
        Token end = next_token();
        if (end.type != TOK_END) {
            fprintf(stderr, "Error: extra characters after expression\n");
        } else {
            printf("= %g\n", result);
        }
    }
    return 0;
}