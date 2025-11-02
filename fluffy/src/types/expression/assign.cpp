#include "expr.hpp"


fluffy::AssignExpr::AssignExpr(std::unique_ptr<Expr>&& value, Token name) :
    value(std::move(value)),
    name(std::move(name)) {
}

auto fluffy::AssignExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}