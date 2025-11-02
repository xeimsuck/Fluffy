#include "expr.hpp"


fluffy::UnaryExpr::UnaryExpr(std::unique_ptr<Expr>&& expr, Token oper) :
    expr(std::move(expr)),
    oper(oper) {
}

auto fluffy::UnaryExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}