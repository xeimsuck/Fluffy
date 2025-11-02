#include "lexer.hpp"
#include <cctype>
#include <unordered_map>
#include <utility>
#include <vector>

static std::unordered_map<std::string, fluffy::TokenType> KEYWORDS = {
    { "and",     fluffy::TokenType::AND },
    { "class",   fluffy::TokenType::CLASS},
    { "else",    fluffy::TokenType::ELSE },
    { "false",   fluffy::TokenType::FALSE },
    { "for",     fluffy::TokenType::FOR },
    { "fn",      fluffy::TokenType::FN },
    { "if",      fluffy::TokenType::IF },
    { "nil",     fluffy::TokenType::NIL },
    { "or",      fluffy::TokenType::OR },
    { "return",  fluffy::TokenType::RETURN },
    { "import",  fluffy::TokenType::IMPORT },
    { "this",    fluffy::TokenType::THIS },
    { "true",    fluffy::TokenType::TRUE },
    { "let",     fluffy::TokenType::LET },
    { "while",   fluffy::TokenType::WHILE },
    { "loop",    fluffy::TokenType::LOOP },
    { "break",   fluffy::TokenType::BREAK }
};

constexpr auto fluffy::Lexer::is_alpha(char sym) -> bool {
    return isalpha(sym) || sym=='_';
}

constexpr auto fluffy::Lexer::is_digit(char sym) -> bool {
    return isdigit(sym);
}

constexpr auto fluffy::Lexer::is_alphanumeric(char sym) -> bool {
    return is_alpha(sym) || isdigit(sym);
}


fluffy::Lexer::Lexer(LexerParams params) : _params(std::move(params)){
}

auto fluffy::Lexer::run(std::string source) -> std::vector<Token> {
    _start = 0;
    _current = 0;
    _line = 1;
    _source = std::move(source);

    while (!is_eof()) {
        scan_token();
        _start = _current;
    }
    _tokens.emplace_back(TokenType::END_OF_FILE, "", _line);

    return std::move(_tokens);
}

auto fluffy::Lexer::scan_token() -> void {
    char sym = advance();

    switch (sym) {
        case '+': 
            add_token(
                match('=') ? TokenType::PLUS_EQUAL : 
                match('+') ? TokenType::PLUS_PLUS :
                TokenType::PLUS
            );
            break;
        case '-': 
            add_token(
                match('=') ? TokenType::MINUS_EQUAL : 
                match('-') ? TokenType::MINUS_MINUS :
                TokenType::MINUS
            );
            break;
        case '*': 
            add_token(match('=') ? TokenType::STAR_EQUAL : TokenType::STAR_EQUAL);
            break;
        case '/': 
            if(match('/')) {
                while (!is_eof() && peek()!='\n') advance();
                ++_line;
            } else if(match('*')) {
                while (!is_eof()) {
                    if(peek()=='*') {
                        advance();
                        if(peek()=='/') {
                            advance();
                            break;
                        }
                    } else if(peek()=='\n') ++_line;
                    advance();
                }
            } else {
                add_token(match('=') ? TokenType::SLASH_EQUAL : TokenType::SLASH);
            }
            break;
        case '>': 
            add_token(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
            break;
        case '<': 
            add_token(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
            break;
        case '!': 
            add_token(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
            break;
        case '=': 
            add_token(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
            break;
        case '(': add_token(TokenType::LEFT_PAREN); break;
        case ')': add_token(TokenType::RIGHT_PAREN); break;
        case '{': add_token(TokenType::LEFT_BRACE); break;
        case '}': add_token(TokenType::RIGHT_BRACE); break;
        case ',': add_token(TokenType::COMMA); break;
        case '.': number(true); break;
        case ':': add_token(TokenType::COLON); break;
        case ';': add_token(TokenType::SEMICOLON); break;
        case ' ':
        case '\t':
        case '\r': break;
        case '\n': ++_line; break;
        case '\"': string(); break;
        default: 
            if(is_digit(sym)) number();
            else if(is_alpha(sym)) identifier();
            else {} // TODO: add error
    }
}

auto fluffy::Lexer::add_token(TokenType type) -> void {
    _tokens.emplace_back(type, _source.substr(_start, _current-_start), _line);
}

auto fluffy::Lexer::add_token(TokenType type, std::string lexeme) -> void {
    _tokens.emplace_back(type, std::move(lexeme), _line);
}


auto fluffy::Lexer::is_eof() -> bool {
    return _current>=_source.size();
}

auto fluffy::Lexer::peek() -> char {
    return is_eof() ? '\0' : _source[_current];
}

auto fluffy::Lexer::advance() -> char {
    return is_eof() ? '\0' : _source[_current++];
}

auto fluffy::Lexer::match(char expect) -> bool {
    if(is_eof() || _source[_current]!=expect) return false;

    ++_current;
    return true;
}

auto fluffy::Lexer::string() -> void {
    std::string value;
    while(!is_eof() && peek()!='\"') {
        if(peek()=='\n') ++_line;

        if(match('\\')) {
            switch (peek()) {
                case '\\': value.push_back('\\'); break;
                case 'n': value.push_back('\n'); break;
                case 't': value.push_back('\t'); break;
                case 'r': value.push_back('\r'); break;
                case 'b': value.push_back('\b'); break;
                case 'f': value.push_back('\f'); break;
                case 'v': value.push_back('\f'); break;
                case 'a': value.push_back('\a'); break;
                default: break; // TODO: add error
            }
        } else {
            value.push_back(advance());
        }
    }

    // If string is not closed 
    if(!match('\"')) {
        // TODO: add error
        return;
    }

    add_token(TokenType::STRING, std::move(value));
}

auto fluffy::Lexer::number(bool fractional) -> void {
    bool failed = false;

    while (is_digit(peek()) || peek()=='.') {
        if(advance()=='.') {
            if(fractional) failed = true;
            else fractional = true;
        }
    }

    if(failed) {
        // TODO: add error
        return;
    }

    // add token
    const auto value = _source.substr(_start, _current-_start);
    add_token(fractional ? TokenType::DECIMAL : TokenType::NUMBER, std::move(value));
}

auto fluffy::Lexer::identifier() -> void {
    while (is_alphanumeric(peek())) advance();

    // add token
    const auto word = _source.substr(_start, _current-_start);
    const auto type = KEYWORDS.contains(word) ? KEYWORDS[word] : TokenType::IDENTIFIER;
    add_token(type);
}


auto fluffy::Lexer::get_params() -> const LexerParams& {
    return _params;
}

auto fluffy::Lexer::set_params(LexerParams params) -> void {
    _params = std::move(params);
}