#include "stmt.hpp"

fluffy::LoopStmt::LoopStmt(std::unique_ptr<Stmt>&& body, 
        std::unique_ptr<Expr>&& condition, 
        std::vector<std::unique_ptr<Stmt>> init,
        std::vector<std::unique_ptr<Expr>> post
   ) : condition(std::move(condition)),
    body(std::move(body)),
    init(std::move(init)),
    post(std::move(post)) {
}

auto fluffy::LoopStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}