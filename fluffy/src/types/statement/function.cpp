#include "stmt.hpp"

fluffy::FunctionStmt::FunctionStmt(Token name, std::vector<Token> params, std::unique_ptr<BlockStmt>&& body) : 
    name(std::move(name)),
    params(std::move(params)),
    body(std::move(body)) {
}

auto fluffy::FunctionStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}