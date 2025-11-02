#include "stmt.hpp"

fluffy::IfStmt::IfStmt(std::unique_ptr<Expr>&& condition, 
    std::unique_ptr<Stmt> if_body, 
    std::unique_ptr<Stmt> else_body
   ) : condition(std::move(condition)),
    if_body(std::move(if_body)),
    else_body(std::move(else_body)) {
}

auto fluffy::IfStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}