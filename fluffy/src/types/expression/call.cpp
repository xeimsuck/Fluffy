#include "expr.hpp"


fluffy::CallExpr::CallExpr(std::vector<std::unique_ptr<Expr>> arguments, std::unique_ptr<Expr>&& callee) :
    arguments(std::move(arguments)),
    callee(std::move(callee)) {
}

auto fluffy::CallExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}