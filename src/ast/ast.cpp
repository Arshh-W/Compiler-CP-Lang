
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace ast {

struct Expr {
	virtual ~Expr() = default;
	virtual void print(std::ostream& out, int indent) const = 0;
};

using ExprPtr = std::unique_ptr<Expr>;

struct IntegerExpr final : Expr {
	std::string value;

	explicit IntegerExpr(std::string value) : value(std::move(value)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "Integer(" << value << ")\n";
	}
};

struct StringExpr final : Expr {
	std::string value;

	explicit StringExpr(std::string value) : value(std::move(value)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "String(\"" << value << "\")\n";
	}
};

struct VariableExpr final : Expr {
	std::string name;

	explicit VariableExpr(std::string name) : name(std::move(name)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "Variable(" << name << ")\n";
	}
};

struct BinaryExpr final : Expr {
	std::string op;
	ExprPtr left;
	ExprPtr right;

	BinaryExpr(std::string op, ExprPtr left, ExprPtr right)
		: op(std::move(op)), left(std::move(left)), right(std::move(right)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "Binary(" << op << ")\n";
		left->print(out, indent + 2);
		right->print(out, indent + 2);
	}
};

struct CallExpr final : Expr {
	std::string callee;
	std::vector<ExprPtr> arguments;

	CallExpr(std::string callee, std::vector<ExprPtr> arguments)
		: callee(std::move(callee)), arguments(std::move(arguments)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "Call(" << callee << ")\n";
		for (const auto& argument : arguments) {
			argument->print(out, indent + 2);
		}
	}
};

struct Stmt {
	virtual ~Stmt() = default;
	virtual void print(std::ostream& out, int indent) const = 0;
};

using StmtPtr = std::unique_ptr<Stmt>;

struct AssignmentStmt final : Stmt {
	std::string name;
	ExprPtr value;

	AssignmentStmt(std::string name, ExprPtr value)
		: name(std::move(name)), value(std::move(value)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "Assignment(" << name << ")\n";
		value->print(out, indent + 2);
	}
};

struct ExpressionStmt final : Stmt {
	ExprPtr expression;

	explicit ExpressionStmt(ExprPtr expression) : expression(std::move(expression)) {}

	void print(std::ostream& out, int indent) const override {
		out << std::string(indent, ' ') << "Expression\n";
		expression->print(out, indent + 2);
	}
};

struct Program {
	std::vector<StmtPtr> statements;

	void print(std::ostream& out) const {
		out << "Program\n";
		for (const auto& statement : statements) {
			statement->print(out, 2);
		}
	}
};

class Parser {
public:
	explicit Parser(const std::vector<Token>& tokens) : tokens(tokens) {}

	Program parse() {
		Program program;
		while (!check(Token::Type::END_OF_FILE)) {
			if (match(Token::Type::Semicolon)) {
				continue;
			}
			program.statements.push_back(statement());
		}
		return program;
	}

	const std::vector<std::string>& errors() const { return diagnostics; }

private:
	const std::vector<Token>& tokens;
	size_t current = 0;
	std::vector<std::string> diagnostics;

	bool check(Token::Type type) const {
		return peek().type == type;
	}

	const Token& peek() const { return tokens[current]; }

	const Token& previous() const { return tokens[current - 1]; }

	bool match(Token::Type type) {
		if (!check(type)) {
			return false;
		}
		++current;
		return true;
	}

	const Token& consume(Token::Type type, const char* message) {
		if (check(type)) {
			++current;
			return previous();
		}
		report(message);
		return peek();
	}

	void report(const std::string& message) {
		std::ostringstream error;
		error << "Line " << peek().line << ": " << message;
		diagnostics.push_back(error.str());
	}

	StmtPtr statement() {
		if (check(Token::Type::Identifier) && current + 1 < tokens.size() &&
			tokens[current + 1].type == Token::Type::Assign) {
			const std::string name(peek().lexeme);
			++current;
			++current;
			ExprPtr value = expression();
			statementTerminator("Expected ';' after assignment.");
			return std::make_unique<AssignmentStmt>(name, std::move(value));
		}

		ExprPtr value = expression();
		statementTerminator("Expected ';' after expression.");
		return std::make_unique<ExpressionStmt>(std::move(value));
	}

	void statementTerminator(const char* message) {
		if (!match(Token::Type::Semicolon) && !check(Token::Type::END_OF_FILE)) {
			report(message);
		}
	}

	ExprPtr expression() { return equality(); }

	ExprPtr equality() {
		ExprPtr left = comparison();
		while (match(Token::Type::Equal) || match(Token::Type::NotEqual)) {
			const std::string op(previous().lexeme);
			ExprPtr right = comparison();
			left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
		}
		return left;
	}

	ExprPtr comparison() {
		ExprPtr left = term();
		while (check(Token::Type::Less) || check(Token::Type::LessEqual) ||
			   check(Token::Type::Greater) || check(Token::Type::GreaterEqual)) {
			++current;
			const std::string op(previous().lexeme);
			ExprPtr right = term();
			left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
		}
		return left;
	}

	ExprPtr term() {
		ExprPtr left = factor();
		while (check(Token::Type::Plus) || check(Token::Type::Minus)) {
			++current;
			const std::string op(previous().lexeme);
			ExprPtr right = factor();
			left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
		}
		return left;
	}

	ExprPtr factor() {
		ExprPtr left = unary();
		while (check(Token::Type::Multiply) || check(Token::Type::Divide) ||
			   check(Token::Type::Modulo)) {
			++current;
			const std::string op(previous().lexeme);
			ExprPtr right = unary();
			left = std::make_unique<BinaryExpr>(op, std::move(left), std::move(right));
		}
		return left;
	}

	ExprPtr unary() {
		if (match(Token::Type::Minus)) {
			ExprPtr operand = unary();
			return std::make_unique<BinaryExpr>("negate", std::make_unique<IntegerExpr>("0"),
												std::move(operand));
		}
		return primary();
	}

	ExprPtr primary() {
		if (match(Token::Type::IntLiteral)) {
			return std::make_unique<IntegerExpr>(std::string(previous().lexeme));
		}
		if (match(Token::Type::StringLiteral)) {
			const std::string lexeme(previous().lexeme);
			return std::make_unique<StringExpr>(lexeme.substr(1, lexeme.size() - 2));
		}
		if (match(Token::Type::Identifier)) {
			const std::string name(previous().lexeme);
			if (match(Token::Type::Paren_open)) {
				std::vector<ExprPtr> arguments;
				if (!check(Token::Type::Paren_closed)) {
					do {
						arguments.push_back(expression());
					} while (match(Token::Type::Comma));
				}
				consume(Token::Type::Paren_closed, "Expected ')' after arguments.");
				return std::make_unique<CallExpr>(name, std::move(arguments));
			}
			return std::make_unique<VariableExpr>(name);
		}
		if (match(Token::Type::Paren_open)) {
			ExprPtr value = expression();
			consume(Token::Type::Paren_closed, "Expected ')' after expression.");
			return value;
		}

		report("Expected an expression.");
		if (!check(Token::Type::END_OF_FILE)) {
			++current;
		}
		return std::make_unique<IntegerExpr>("0");
	}
};

} // namespace ast