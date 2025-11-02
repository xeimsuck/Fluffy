#pragma once

namespace fluffy {

struct LoopStmt;
struct IfStmt;
struct BlockStmt;
struct BreakStmt;
struct ExpressionStmt;
struct FunctionStmt;
struct LetStmt;
struct ReturnStmt;
struct ClassStmt;

// Visitor pattern for statements
struct StmtVisitor {
    virtual ~StmtVisitor() = default;

    virtual auto visit(const LoopStmt&) -> void = 0;
    virtual auto visit(const IfStmt&) -> void = 0;
    virtual auto visit(const BlockStmt&) -> void = 0;
    virtual auto visit(const BreakStmt&) -> void = 0;
    virtual auto visit(const ExpressionStmt&) -> void = 0;
    virtual auto visit(const FunctionStmt&) -> void = 0;
    virtual auto visit(const LetStmt&) -> void = 0;
    virtual auto visit(const ReturnStmt&) -> void = 0;
    virtual auto visit(const ClassStmt&) -> void = 0;
};

}