#pragma once
#include "params.hpp"
#include <string>
#include <vector>
#include "../types/token.hpp"

namespace fluffy {

class Lexer {
    LexerParams _params; 

    std::vector<Token> _tokens;
    int _start = 0, _current = 0, _line = 1;
    std::string _source;

public:
    explicit Lexer(LexerParams params);
    auto run(std::string source) -> std::vector<Token>;

    auto get_params() -> const LexerParams&;
    auto set_params(LexerParams params) -> void;
    
    static constexpr auto is_alpha(char sym) -> bool;
    static constexpr auto is_digit(char sym) -> bool;
    static constexpr auto is_alphanumeric(char sym) -> bool;

private:
    auto is_eof() -> bool;  
    auto peek() -> char; 
    auto add_token(TokenType type) -> void; 
    auto add_token(TokenType type, std::string lexeme) -> void; 
    auto advance() -> char; 
    auto match(char expect) -> bool;

    auto string() -> void;
    auto number(bool fractional = false) -> void;
    auto identifier() -> void;

    auto scan_token() -> void;
};

}