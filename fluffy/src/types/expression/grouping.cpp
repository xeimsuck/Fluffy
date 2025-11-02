#include "expr.hpp"


fluffy::GroupingExpr::GroupingExpr(std::unique_ptr<Expr>&& expr) :
    expr(std::move(expr)){
}

auto fluffy::GroupingExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}