#include "stmt.hpp"
#include "visitor.hpp"

fluffy::ClassStmt::ClassStmt(Token name, 
        std::vector<Token> bases, 
        std::vector<std::unique_ptr<FunctionStmt>> methods, 
        std::vector<std::unique_ptr<LetStmt>> variables) : 
    name(std::move(name)),
    bases(std::move(bases)),
    methods(std::move(methods)),
    variables(std::move(variables)) {
}

auto fluffy::ClassStmt::accept(fluffy::StmtVisitor& visitor) -> void {
    visitor.visit(*this);
}