#pragma once
#include "visitor.hpp"
#include "../token.hpp"
#include <vector>
#include <memory>

namespace fluffy {

// Visitor pattern for expressions
struct Expr {
    virtual ~Expr() = default;

    virtual auto accept(ExprVissitor& visitor) -> void = 0;
};

// Literals
// expr
struct LiteralExpr : Expr {
    LiteralExpr(Token token);

    auto accept(ExprVissitor& visitor) -> void final;

    Token token;
};


// Variables
// let stmt
struct VariableExpr : Expr {
    VariableExpr(Token name);

    auto accept(ExprVissitor& visitor) -> void final;

    Token name;
};


// Binary expressions
// expr + expr
struct BinaryExpr : Expr {
    BinaryExpr(std::unique_ptr<Expr>&& left, std::unique_ptr<Expr>&& right, Token oper);

    auto accept(ExprVissitor& visitor) -> void final;

    std::unique_ptr<Expr> left, right;
    Token oper;
};


// Assign
// stmt = expr
struct AssignExpr : Expr {
    AssignExpr(std::unique_ptr<Expr>&& value, Token name);

    auto accept(ExprVissitor& visitor) -> void final;

    std::unique_ptr<Expr> value;
    Token name;
};


// Call
// expr()
struct CallExpr : Expr {
    CallExpr(std::vector<std::unique_ptr<Expr>> params, std::unique_ptr<Expr>&& callee);

    auto accept(ExprVissitor& visitor) -> void final;

    std::vector<std::unique_ptr<Expr>> arguments;
    std::unique_ptr<Expr> callee;
    // Token callee;
};

// Call
// (expr)
struct GroupingExpr : Expr {
    GroupingExpr(std::unique_ptr<Expr>&& expr);

    auto accept(ExprVissitor& visitor) -> void final;


    std::unique_ptr<Expr> expr;
    // Token callee;
};

// Logical
// expr==expr
struct LogicalExpr : Expr {
    LogicalExpr(std::unique_ptr<Expr>&& left, std::unique_ptr<Expr>&& right, Token oper);

    auto accept(ExprVissitor& visitor) -> void final;

    std::unique_ptr<Expr> left, right;
    Token oper;
};

// Member
// expr.expr
struct MemberExpr : Expr {
    MemberExpr(std::unique_ptr<Expr>&& super, std::unique_ptr<Expr>&& member);

    auto accept(ExprVissitor& visitor) -> void final;

    std::unique_ptr<Expr> super, member;
};

// Unary
// ++expr
struct UnaryExpr : Expr {
    UnaryExpr(std::unique_ptr<Expr>&& expr, Token oper);

    auto accept(ExprVissitor& visitor) -> void final;

    std::unique_ptr<Expr> expr;
    Token oper;
};

}