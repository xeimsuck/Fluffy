#pragma once
#include <memory>
#include <string>
#include <vector>
#include <types/statement/stmt.hpp>
#include "parse_error.hpp"
#include "params.hpp"


namespace fluffy {

class Parser {
    [[maybe_unused]] ParserParams _params;
    std::vector<Token>* _tokens = nullptr;
    int _current = 0;

public:
    explicit Parser(ParserParams params);
    auto run(std::vector<Token>& tokens) -> std::vector<std::unique_ptr<Stmt>>;

private:
    auto expr() -> std::unique_ptr<Expr>;
    auto assignment() -> std::unique_ptr<Expr>;
    auto logical_or() -> std::unique_ptr<Expr>;
    auto logical_and() -> std::unique_ptr<Expr>;
    auto equality() -> std::unique_ptr<Expr>;
    auto comparison() -> std::unique_ptr<Expr>;
    auto term() -> std::unique_ptr<Expr>;
    auto factor() -> std::unique_ptr<Expr>;
    auto binary_assignment() -> std::unique_ptr<Expr>;
    auto unary() -> std::unique_ptr<Expr>;
    auto call() -> std::unique_ptr<Expr>;
    auto member() -> std::unique_ptr<Expr>;
    auto primary() -> std::unique_ptr<Expr>;
    auto finish_call(std::unique_ptr<Expr>&& callee) -> std::unique_ptr<Expr>;

    auto parse_declaration() -> std::unique_ptr<Stmt>;
    auto parse_let(bool expected_semicolon = true) -> std::unique_ptr<LetStmt>;
    auto parse_block() -> std::unique_ptr<BlockStmt>;
    auto parse_statement() -> std::unique_ptr<Stmt>;
    auto parse_expression() -> std::unique_ptr<ExpressionStmt>;
    auto parse_function(const std::string& kind) -> std::unique_ptr<FunctionStmt>;
    auto parse_class() -> std::unique_ptr<ClassStmt>;
    auto parse_if() -> std::unique_ptr<IfStmt>;
    auto parse_while() -> std::unique_ptr<LoopStmt>;
    auto parse_for() -> std::unique_ptr<LoopStmt>;
    auto parse_loop() -> std::unique_ptr<LoopStmt>;
    auto parse_return() -> std::unique_ptr<ReturnStmt>;
    auto parse_break() -> std::unique_ptr<BreakStmt>;

    auto synchronize() -> void;
    auto error(const Token& token, const std::string& error) -> ParseError;

    [[nodiscard]] auto is_eof() const -> bool;
    [[nodiscard]] auto check(TokenType type) const -> bool;

    auto advance() -> Token&;
    auto consume(TokenType type, const std::string& msg) -> Token&;

    [[nodiscard]] auto peek() const -> Token&;
    [[nodiscard]] auto previous() const -> Token&;

    template<TokenType... T>
    auto match() -> bool {
        for(decltype(auto) type : {T...}) {
            if(check(type)) {
                advance();
                return true;
            }
        }
        return false;
    }
};

}