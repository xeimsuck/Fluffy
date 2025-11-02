#pragma once
#include <memory>
#include <vector>
#include <optional>
#include "visitor.hpp"
#include "../expression/expr.hpp"

namespace fluffy {

struct Stmt {
    virtual ~Stmt() = default;

    virtual auto accept(StmtVisitor& visitor) -> void = 0;
};


/*
    Statements for loops (while, for)

    {
        init exprs
        loop(cond expr) { 
            body // list of statements
            post // list of exprs
        }
    }
*/
struct LoopStmt : Stmt {
    LoopStmt(std::unique_ptr<Stmt>&& body,
        std::unique_ptr<Expr>&& condition = nullptr, 
        std::vector<std::unique_ptr<Stmt>> init = {},
        std::vector<std::unique_ptr<Expr>> post  = {}
    );

    auto accept(StmtVisitor& visitor) -> void final;

    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> body;
    std::vector<std::unique_ptr<Stmt>> init;
    std::vector<std::unique_ptr<Expr>> post;
};

/*
    If-Else statement

    if(expr) {
        body
    } else {
        body
    }
*/
struct IfStmt : Stmt {
    IfStmt(std::unique_ptr<Expr>&& condition, 
        std::unique_ptr<Stmt> if_body, 
        std::unique_ptr<Stmt> else_body
    );

    auto accept(StmtVisitor& visitor) -> void final;

    std::unique_ptr<Expr> condition;
    std::unique_ptr<Stmt> if_body, else_body;
};

/*
    Block of statements

    {
        List of stmt 
    }
*/
struct BlockStmt : Stmt {
    BlockStmt(std::vector<std::unique_ptr<Stmt>> stmts);

    auto accept(StmtVisitor& visitor) -> void final;

    std::vector<std::unique_ptr<Stmt>> stmts;
};

/*
    Break
*/
struct BreakStmt : Stmt {
    BreakStmt() = default;

    auto accept(StmtVisitor& visitor) -> void final;
};

/*
    Any expression
*/
struct ExpressionStmt : Stmt {
    ExpressionStmt(std::unique_ptr<Expr>&& expr);

    auto accept(StmtVisitor& visitor) -> void final;

    std::unique_ptr<Expr> expr;
};


/*
    Function statement

    name(params) {
        body
    }
*/
struct FunctionStmt : Stmt {
    FunctionStmt(Token name, std::vector<Token> params, std::unique_ptr<BlockStmt>&& body);

    auto accept(StmtVisitor& visitor) -> void final;

    Token name;
    std::vector<Token> params;
    std::unique_ptr<BlockStmt> body;
};


/*
    Let statement

    let name = expr;
*/
struct LetStmt : Stmt {
    LetStmt(Token name, std::unique_ptr<Expr>&& initializer, std::optional<Token> type = std::nullopt);

    auto accept(StmtVisitor& visitor) -> void final;

    Token name;
    std::unique_ptr<Expr> initializer;
    std::optional<Token> type;
};


/*
    Return statement

    return expr;
*/
struct ReturnStmt : Stmt {
    ReturnStmt(std::unique_ptr<Expr>&& value);

    auto accept(StmtVisitor& visitor) -> void final;

    std::unique_ptr<Expr> value;
};


/*
    Class

    class name : inherits {
        methods
        variables
    }
*/
struct ClassStmt : Stmt {
    ClassStmt(Token name, 
        std::vector<Token> bases, 
        std::vector<std::unique_ptr<FunctionStmt>> methods, 
        std::vector<std::unique_ptr<LetStmt>> variables
    );

    auto accept(StmtVisitor& visitor) -> void final;

    Token name;
    std::vector<Token> bases;
    std::vector<std::unique_ptr<FunctionStmt>> methods;
    std::vector<std::unique_ptr<LetStmt>> variables;
};

}