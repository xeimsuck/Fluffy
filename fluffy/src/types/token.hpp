#pragma once
#include <string>

namespace fluffy{

enum class TokenType {
    // Single-character tokens.
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,
    COLON,

    // One or two character tokens.
    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,
    PLUS_EQUAL, MINUS_EQUAL,
    STAR_EQUAL, SLASH_EQUAL,
    PLUS_PLUS, MINUS_MINUS,

    // Literals.
    IDENTIFIER, STRING, NUMBER, DECIMAL,

    // Keywords.
    AND, CLASS, ELSE, FALSE, FN, FOR, IF, NIL, OR,
    RETURN, THIS, TRUE, LET, WHILE, BREAK, LOOP, IMPORT,

    END_OF_FILE
};

struct Token {
    TokenType type;
    std::string lexeme;
    int line;
};

}