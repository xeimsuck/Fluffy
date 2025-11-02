#include "stmt.hpp"
#include "visitor.hpp"

fluffy::BlockStmt::BlockStmt(std::vector<std::unique_ptr<Stmt>> stmts) :
    stmts(std::move(stmts)) {
}

auto fluffy::BlockStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}