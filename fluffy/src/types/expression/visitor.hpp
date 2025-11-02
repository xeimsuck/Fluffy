#pragma once

namespace fluffy {

struct BinaryExpr;
struct LiteralExpr;
struct VariableExpr;
struct AssignExpr;
struct CallExpr;
struct GroupingExpr;
struct LogicalExpr;
struct MemberExpr;
struct UnaryExpr;

// Visitor pattern for expressions
struct ExprVissitor {
    virtual ~ExprVissitor() = default;

    virtual auto visit(const BinaryExpr&) -> void = 0;
    virtual auto visit(const LiteralExpr&) -> void = 0;
    virtual auto visit(const VariableExpr&) -> void = 0;
    virtual auto visit(const AssignExpr&) -> void = 0;
    virtual auto visit(const CallExpr&) -> void = 0;
    virtual auto visit(const GroupingExpr&) -> void = 0;
    virtual auto visit(const LogicalExpr&) -> void = 0;
    virtual auto visit(const MemberExpr&) -> void = 0;
    virtual auto visit(const UnaryExpr&) -> void = 0;
};

}