#include "expr.hpp"


fluffy::LogicalExpr::LogicalExpr(std::unique_ptr<Expr>&& left, std::unique_ptr<Expr>&& right, Token oper) :
    left(std::move(left)),
    right(std::move(right)),
    oper(oper) {
}

auto fluffy::LogicalExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}