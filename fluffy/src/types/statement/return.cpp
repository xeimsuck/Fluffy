#include "stmt.hpp"

fluffy::ReturnStmt::ReturnStmt(std::unique_ptr<Expr>&& value) : 
    value(std::move(value)) {
}

auto fluffy::ReturnStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}