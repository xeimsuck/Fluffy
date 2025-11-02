#include "expr.hpp"


fluffy::BinaryExpr::BinaryExpr(std::unique_ptr<Expr>&& left, std::unique_ptr<Expr>&& right, Token oper) :
    left(std::move(left)),
    right(std::move(right)),
    oper(oper) {
}

auto fluffy::BinaryExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}