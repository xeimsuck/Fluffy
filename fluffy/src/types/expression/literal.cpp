#include "expr.hpp"


fluffy::LiteralExpr::LiteralExpr(Token token) :
    token(std::move(token)) {
}

auto fluffy::LiteralExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}