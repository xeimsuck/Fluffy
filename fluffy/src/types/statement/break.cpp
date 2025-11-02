#include "stmt.hpp"

auto fluffy::BreakStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}