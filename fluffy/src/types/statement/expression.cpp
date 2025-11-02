#include "stmt.hpp"

fluffy::ExpressionStmt::ExpressionStmt(std::unique_ptr<Expr>&& expr) : expr(std::move(expr)) {
}

auto fluffy::ExpressionStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}