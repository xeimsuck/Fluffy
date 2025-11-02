#include "expr.hpp"


fluffy::MemberExpr::MemberExpr(std::unique_ptr<Expr>&& super, std::unique_ptr<Expr>&& member) :
    super(std::move(super)),
    member(std::move(member)) {
}

auto fluffy::MemberExpr::accept(ExprVissitor& visitor) -> void {
    visitor.visit(*this);
}