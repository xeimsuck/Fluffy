#include "parser.hpp"
#include "parse_error.hpp"
#include "types/expression/expr.hpp"
#include "types/statement/stmt.hpp"
#include "types/token.hpp"
#include <format>
#include <memory>
#include <types/constants.hpp>

fluffy::Parser::Parser(ParserParams params) : _params(std::move(params)) {
}

auto fluffy::Parser::run(std::vector<Token>& tokens) -> std::vector<std::unique_ptr<Stmt>> {
    _tokens = &tokens;
    _current = 0;

    std::vector<std::unique_ptr<Stmt>> statements;

    while(!is_eof()) {
        statements.push_back(parse_declaration());
    }

    return statements;
}



/*!
 * @return true if current token type is END_OF_FILE
 */
auto fluffy::Parser::is_eof() const -> bool {
    return peek().type==TokenType::END_OF_FILE;
}


/*!
 * @brief check current type
 * @param type expected type
 * @return true if a current type same as a expected type
 */
auto fluffy::Parser::check(const TokenType type) const -> bool {
    if(is_eof()) return false;
    return type == peek().type;
}


/*!
 * @brief return current token and advance
 * @return current token
 */
auto fluffy::Parser::advance() -> Token& {
    if(!is_eof()) ++_current;
    return previous();
}


/*!
 * @brief advance if a current token is expected else throw parse_error
 * @param type expected type
 * @param msg message in parse_error
 * @return current token
 */
auto fluffy::Parser::consume(const TokenType type, const std::string &msg) -> Token& {
    if(check(type)) return advance();
    throw error(peek(), msg);
}


auto fluffy::Parser::error(const Token& token, const std::string& msg) -> ParseError {
    ParseError err(msg, token.line, token.type==TokenType::END_OF_FILE ?
				" at end" :
				std::format(" at '{}'", token.lexeme));
    return err;
}

/*!
 * @return current token
 */
auto fluffy::Parser::peek() const -> Token& {
    return (*_tokens)[_current];
}


/*!
 * @return previously token
 */
auto fluffy::Parser::previous() const -> Token& {
    return (*_tokens)[_current-1];
}

/*!
 * @brief parse expr productions
 * @return expression
 */
auto fluffy::Parser::expr() -> std::unique_ptr<Expr> {
    return assignment();
}

/*!
 * @brief parse expr productions
 * @return expression
 */
auto fluffy::Parser::assignment() -> std::unique_ptr<Expr> {
    auto expr = logical_or();

    if(match<TokenType::EQUAL>()) {
        decltype(auto) equals = previous();
        auto value = this->expr();

        if(const auto var = dynamic_cast<VariableExpr*>(expr.get())) {
            return std::make_unique<AssignExpr>(std::move(value), var->name);
        }

        throw error(equals, "Invalid assigment variable");
    }

    return expr;
}

/*!
 * @brief parse logical_or production
 * @return expression
 */
auto fluffy::Parser::logical_or() -> std::unique_ptr<Expr>{
	auto expr = logical_and();

	if(match<TokenType::OR>()) {
		const auto& oper = previous();
		auto right = logical_and();

		return std::make_unique<LogicalExpr>(std::move(expr), std::move(right), oper);
	}

	return expr;
}


/*!
 * @brief parse logical_and production
 * @return expression
 */
auto fluffy::Parser::logical_and() -> std::unique_ptr<Expr> {
	auto expr = equality();

	if(match<TokenType::AND>()) {
		const auto& oper = previous();
		auto right = equality();

		return std::make_unique<LogicalExpr>(std::move(expr), std::move(right), oper);
	}

	return expr;
}

/*!
 * @brief parse equality productions
 * @return expression
 */
auto fluffy::Parser::equality() -> std::unique_ptr<fluffy::Expr>{
    decltype(auto) expr = comparison();

    while (match<TokenType::EQUAL_EQUAL, TokenType::BANG_EQUAL>()) {
        decltype(auto) oper = previous();
        decltype(auto) right = comparison();

        expr = std::make_unique<BinaryExpr>(std::move(expr), std::move(right), oper);
    }

    return expr;
}


/*!
 * @brief parse comparison productions
 * @return expression
 */
auto fluffy::Parser::comparison() -> std::unique_ptr<Expr>{
    decltype(auto) expr = term();

    while (match<TokenType::GREATER, 
            TokenType::GREATER_EQUAL, 
            TokenType::LESS, 
            TokenType::LESS_EQUAL>()
        ) {
        decltype(auto) oper = previous();
        decltype(auto) right = term();

        expr = std::make_unique<BinaryExpr>(std::move(expr), std::move(right), oper);
    }

    return expr;
}

/*!
 * @brief parse term productions
 * @return expression
 */
auto fluffy::Parser::term() -> std::unique_ptr<Expr>{
    decltype(auto) expr = factor();

    while (match<TokenType::PLUS, TokenType::MINUS>()) {
        auto oper = previous();
        auto right = factor();
        expr = std::make_unique<BinaryExpr>(std::move(expr), std::move(right), std::move(oper));
    }

    return expr;
}


/*!
 * @brief parse factor productions
 * @return expression
 */
auto fluffy::Parser::factor() -> std::unique_ptr<Expr>{
    decltype(auto) expr = binary_assignment();

    while (match<TokenType::STAR, TokenType::SLASH>()) {
        auto oper = previous();
        auto right = unary();

        expr = std::make_unique<BinaryExpr>(std::move(expr), std::move(right), std::move(oper));
    }

    return expr;
}

/*!
 * @brief parse binary assignment productions
 * @return expression
 */
auto fluffy::Parser::binary_assignment() -> std::unique_ptr<Expr> {
    using enum TokenType;
	auto expr = this->unary();

	if(match<PLUS_EQUAL, MINUS_EQUAL, SLASH_EQUAL, STAR_EQUAL>()) {
		auto equals= previous();
		auto value = this->unary();

		if(const auto var = dynamic_cast<VariableExpr*>(expr.get())) {
            equals.type = 
                equals.type==PLUS_EQUAL ? PLUS :
                equals.type==MINUS_EQUAL ? MINUS : 
                equals.type==SLASH_EQUAL ? SLASH :
                STAR; // STAR_EQUAL
            auto binary = std::make_unique<BinaryExpr>(std::move(expr), std::move(value), std::move(equals));

			return std::make_unique<AssignExpr>(std::move(binary), var->name);
		}

		throw error(std::move(equals), "Invalid assignment target.");
	}

	return expr;
}

/*!
 * @brief parse unary productions
 * @return expression
 */
auto fluffy::Parser::unary() -> std::unique_ptr<Expr>{
    using enum TokenType;

    if(match<BANG, MINUS>()) {
        auto oper = previous();
        return std::make_unique<UnaryExpr>(call(), std::move(oper));
    }

    // Only for variables
    if(match<PLUS_PLUS, MINUS_MINUS>()) {
        auto oper = previous();
        auto expr = this->call();

        if(dynamic_cast<VariableExpr*>(expr.get())) { // const auto var = 
            return std::make_unique<UnaryExpr>(std::move(expr), std::move(oper));
        }

        throw error(std::move(oper), "Expression is not assingable");
    }

    return call();
}

/*!
 * @brief parse call productions
 * @return expression
 */
auto fluffy::Parser::call() -> std::unique_ptr<Expr> {
	auto expr = member();

	while(match<TokenType::LEFT_PAREN>()) {
		expr = finish_call(std::move(expr));
	}

	return expr;
}

/*!
 * @brief parse sub productions
 * @return expression
 */
auto fluffy::Parser::member() -> std::unique_ptr<Expr> {
	decltype(auto) expr = primary();

	while (match<TokenType::DOT>()) {
		auto mem = primary();
		expr = std::make_unique<MemberExpr>(std::move(expr), std::move(mem));
	}

	return expr;
}


/*!
 * @brief parse primary productions
 * @return expression
 */
auto fluffy::Parser::primary() -> std::unique_ptr<Expr> {
    using enum TokenType;

    if(match<TRUE, FALSE, NIL, NUMBER, STRING>()) { 
        return std::make_unique<LiteralExpr>(previous());
    } else if(match<IDENTIFIER>()) { 
        return std::make_unique<VariableExpr>(previous());
    } else if(match<LEFT_PAREN>()) {
        auto expr = std::make_unique<GroupingExpr>(this->expr());
        consume(RIGHT_PAREN, "Expected \')\' after expression.");

        return expr;
    }

    throw error(peek(), "Expected expression.");
}


auto fluffy::Parser::finish_call(std::unique_ptr<Expr> &&callee) -> std::unique_ptr<Expr> {
	std::vector<std::unique_ptr<Expr>> arguments;

	if(!check(TokenType::RIGHT_PAREN)) {
		do {
			if (arguments.size() >= constants::MAX_FUNCTION_ARITY) {
				throw error(peek(), std::format("Can't have more than {} arguments.", constants::MAX_FUNCTION_ARITY));
			}
			arguments.push_back(this->expr());
		} while (match<TokenType::COMMA>());
	}

    // decltype(auto) paren = 
	consume(TokenType::RIGHT_PAREN, "Expected ')' after arguments.");

	return std::make_unique<CallExpr>(std::move(arguments), std::move(callee));
}




/*!
 * @brief parse current declaration
 * @return declaration statement
 */
auto fluffy::Parser::parse_declaration() -> std::unique_ptr<Stmt> {
	try {
		if(match<TokenType::LET>()) {
			return parse_declaration();
		}
		return parse_statement();
	} catch (const ParseError& ex) {
		synchronize();
		return nullptr;
	}
}



/*!
 * @brief parse variable declaration
 * @return variable declaration statement
 */
auto fluffy::Parser::parse_let(bool expected_semicolon) -> std::unique_ptr<LetStmt> {
	auto name = consume(TokenType::IDENTIFIER, "Expected variable name.");

	std::unique_ptr<Expr> initializer;
	if(match<TokenType::EQUAL>()) {
		initializer = expr();
	}

	if(expected_semicolon) consume(TokenType::SEMICOLON, "Expected ; after variable declaration.");

	return std::make_unique<LetStmt>(std::move(name), std::move(initializer));
}




/*!
 * @brief parse a current statement
 * @return statement
 */
auto fluffy::Parser::parse_statement() -> std::unique_ptr<Stmt> {
    using enum TokenType;

	if(match<LEFT_BRACE>()) return parse_block();
	if(match<IF>()) return parse_if();
	if(match<WHILE>()) return parse_while();
	if(match<FOR>()) return parse_for();
	if(match<LOOP>()) return parse_loop();
	if(match<FN>()) return parse_function("function");
	if(match<RETURN>()) return parse_return();
	if(match<BREAK>()) return parse_break();
	if(match<CLASS>()) return parse_class();

    return parse_expression();
}


/*!
 * @brief parse a current block (lexical scope)
 * @return block
 */
auto fluffy::Parser::parse_block() -> std::unique_ptr<BlockStmt> {
	std::vector<std::unique_ptr<Stmt>> statements;

	while (!check(TokenType::RIGHT_BRACE) && !is_eof()) {
		statements.push_back(parse_declaration());
	}

	consume(TokenType::RIGHT_BRACE, "Expected '}' after block.");

	return std::make_unique<BlockStmt>(std::move(statements));
}


/*!
 * @brief parse expression
 * @return expression statement
 */
auto fluffy::Parser::parse_expression() -> std::unique_ptr<ExpressionStmt> {
    decltype(auto) expr = this->expr();
    
    consume(TokenType::SEMICOLON, "Expected ; after expression.");

    return std::make_unique<ExpressionStmt>(std::move(expr));
}


/*!
 * @brief parse function
 * @param kind kind of function (class method or function)
 * @return function statement
 */
auto fluffy::Parser::parse_function(const std::string &kind) -> std::unique_ptr<FunctionStmt> {
    using enum TokenType;

	auto name = consume(IDENTIFIER, std::format("Expected {} name.", kind));

	consume(LEFT_PAREN, std::format("Expected '(' after {} name.", kind));

	std::vector<Token> params;
	if(!check(RIGHT_PAREN)) {
		do {
			if (params.size() >= constants::MAX_FUNCTION_ARITY) {
				error(peek(), std::format("Can't have more than {} parameters.", constants::MAX_FUNCTION_ARITY));
			}
			params.push_back(consume(IDENTIFIER, "Expect parameter name."));
		} while (match<COMMA>());
	}

	consume(RIGHT_PAREN, "Expected ')' after parameters.");
	consume(LEFT_BRACE, "Expected '{' before " + kind + " body.");

    auto body = parse_block();

	return std::make_unique<FunctionStmt>(std::move(name), std::move(params), std::move(body));
}


/*!
 * @brief class statement
 * @return class declaration
 */
auto fluffy::Parser::parse_class() -> std::unique_ptr<ClassStmt> {
    using enum TokenType;

	auto name = consume(IDENTIFIER,"Expected class name.");

	std::vector<Token> bases;
	if(match<COLON>()) {
		do {
			bases.push_back(consume(IDENTIFIER, "Expected class name."));
		} while(match<COMMA>());
	}

	consume(LEFT_BRACE, "Expected '{' before class body.");

	std::vector<std::unique_ptr<FunctionStmt>> methods;
	std::vector<std::unique_ptr<LetStmt>> variables;
	while(!check(RIGHT_BRACE) && !is_eof()) {
		if(match<FN>()) {
			methods.push_back(parse_function("method"));
		} else if(match<LET>()) {
			variables.push_back(parse_let());
		} else {
			throw error(peek(), "Invalid class member.");
		}
	}

	consume(RIGHT_BRACE, "Expected '}' after class body.");

	return std::make_unique<ClassStmt>(std::move(name), std::move(bases), std::move(methods), std::move(variables));
}


/*!
 * @brief parse if-else
 * @return if-else statement
 */
auto fluffy::Parser::parse_if() -> std::unique_ptr<IfStmt>{
    using enum TokenType;

	consume(LEFT_PAREN, "Expected '(' after 'if'.");
	auto conditional = expr();
	consume(RIGHT_PAREN, "Expected ')' after 'if'.");

	std::unique_ptr<Stmt> if_branch = parse_statement(), else_branch = nullptr;
	if(match<ELSE>()) {
		else_branch = parse_statement();
	}

	return std::make_unique<IfStmt>(std::move(conditional), std::move(if_branch), std::move(else_branch));
}


/*!
 * @brief parse loop
 */
auto fluffy::Parser::parse_loop() -> std::unique_ptr<LoopStmt> {
	auto body = parse_statement();

	return std::make_unique<LoopStmt>(std::move(body));
}



/*!
 * @brief parse while loop
 * @return while loop statement
 */
auto fluffy::Parser::parse_while() -> std::unique_ptr<LoopStmt> {
    using enum TokenType;

	consume(LEFT_PAREN, "Expected '(' after 'while'.");
	auto conditional = expr();
	consume(RIGHT_PAREN, "Expected ')' after 'while'.");

	auto body = parse_statement();

	return std::make_unique<LoopStmt>(std::move(body), std::move(conditional));
}

/*!
 * @brief parse for-loop
 * @return for-loop statement
 */
auto fluffy::Parser::parse_for() -> std::unique_ptr<LoopStmt>{
    using enum TokenType;

	consume(LEFT_PAREN, "Expected '(' after 'for'");

	std::vector<std::unique_ptr<Stmt>> init;
	if(!match<SEMICOLON>()) {
        do {
            init.push_back(parse_let(false));
        } while(match<COMMA>());
	}
    consume(SEMICOLON, "Expected ';' after initializations");


	std::unique_ptr<Expr> conditional;
	if(check(SEMICOLON)) conditional = std::make_unique<LiteralExpr>(Token(TRUE, "true"));
	else conditional = expr();
	consume(SEMICOLON, "Expected ';' after conditional");

	std::vector<std::unique_ptr<Expr>> post;
	if(!check(RIGHT_PAREN)) {
		do {
            post.push_back(expr());
        } while(match<COMMA>());
	}

	consume(RIGHT_PAREN, "Expected ')'");

	auto body = parse_statement();

	return std::make_unique<LoopStmt>(std::move(body), std::move(conditional), std::move(init), std::move(post));
}


/*!
 * @brief parse return
 */
auto fluffy::Parser::parse_return() -> std::unique_ptr<ReturnStmt>{
	auto keyword = previous();

	std::unique_ptr<Expr> value;
	if(!check(TokenType::SEMICOLON)) {
		value = expr();
	}

	consume(TokenType::SEMICOLON, "Expected ';' after return value");

	return std::make_unique<ReturnStmt>(std::move(value));
}


/*!
 * @brief parse 'break'
 */
auto fluffy::Parser::parse_break() -> std::unique_ptr<BreakStmt>{
	consume(TokenType::SEMICOLON, "Expected ; after 'break'");

	return std::make_unique<BreakStmt>();
}


/*!
 * @brief synchronize in panic mode
 */
auto fluffy::Parser::synchronize() -> void {
    using enum TokenType;

    advance();

    while (!is_eof()) {
        if (previous().type == SEMICOLON) return;

        switch (peek().type) {
            case CLASS:
            case FN:
            case LET:
            case FOR:
            case IF:
            case WHILE:
            case RETURN:
              return;
          default: break;
        }

        advance();
    }
}