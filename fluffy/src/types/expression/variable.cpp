#include "expr.hpp"


fluffy::VariableExpr::VariableExpr(Token name) :
    name(std::move(name)) {
}

auto fluffy::VariableExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}