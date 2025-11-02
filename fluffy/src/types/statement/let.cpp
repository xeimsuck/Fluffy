#include "stmt.hpp"

fluffy::LetStmt::LetStmt(Token name, std::unique_ptr<Expr>&& initializer, std::optional<Token> type) : 
    name(std::move(name)),
    initializer(std::move(initializer)),
    type(std::move(type)) {
}

auto fluffy::LetStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}