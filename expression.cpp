#include"expression.h"
#include"parser/tokenizer.h"
#include"./util/exception.h"
#include<cmath>
#include<string>
#include<memory>
#include<list>
#include<stack>
#include<vector>
#include<variant>
#include<iostream>

namespace hw1 {

	Literal::Literal(int val): val(val) { }
	int Literal::evaluate() const {
		return val;
	};
	std::unique_ptr<Expr> Literal::clone() const {
		return std::unique_ptr<Expr>(new Literal(val));
	}

	Unary::Unary(char op, const Expr& expr): op_(op), expr_(expr.clone()) { };
	std::unique_ptr<Expr> Unary::clone() const {
		return std::unique_ptr<Expr>(new Unary(op_, *expr_));
	}
	int Unary::evaluate() const {
		auto op = BinOpReg::instance().find(op_);
		if(!op) throw UnknownBinaryOperation(std::string(1, op_));

		return op->exec(0, expr_->evaluate());
	};

	Binary::Binary(char op, const Expr& lexpr, const Expr& rexpr) :
		lexpr_(lexpr.clone()), rexpr_(rexpr.clone()), op_(op) { }
	std::unique_ptr<Expr> Binary::clone() const {
		return std::unique_ptr<Expr>(new Binary(op_, *lexpr_, *rexpr_));
	}
	int Binary::evaluate() const {
		auto op = BinOpReg::instance().find(op_);
		if(!op) throw UnknownBinaryOperation(std::string(1, op_));

		return op->exec(lexpr_->evaluate(), rexpr_->evaluate());
	}

	void collapse_ops(std::list<ExprItem>& l, const std::vector<const BinOp*>& ops) {
		for(const auto& op: ops) {

			const bool right = BinOpReg::instance().assoc(op->level()) == OpAssoc::Right;
			while(true) {
				auto target = l.end();
				for(auto it = l.begin(); it != l.end(); it ++) {
					char* op_symbol = std::get_if<char>(&*it);
					if(op_symbol && *op_symbol == op->symbol()) {
						target = it;
						if(!right) break;
					}

				}
				if(target == l.end()) break;

				if(target == l.begin() || std::next(target) == l.end()) {
					throw BadExpression();
				}
				auto left = std::prev(target);
				auto right = std::next(target);
				auto* lexpr = std::get_if<ExprPtr>(&*left);
				auto* rexpr = std::get_if<ExprPtr>(&*right);

				if (!lexpr || !rexpr) throw BadExpression();
				ExprPtr new_expr = std::make_unique<Binary>(op->symbol(), **lexpr, **rexpr);
				auto pos = l.erase(left, std::next(right));
				l.insert(pos, ExprItem{std::move(new_expr)});

			}

		}
	}

	ExprPtr collapse(std::list<ExprItem>& l) {
		for(auto level: op_levels) {
			collapse_ops(l, BinOpReg::instance().level(level));
		}
		if(l.size() != 1) throw BadExpression();
		auto* e = std::get_if<ExprPtr>(&*l.begin());
		if(!e) throw BadExpression();

		return std::move(*e);
	}

	void resolve_brackets(std::list<ExprItem>& l) {
		auto it = l.begin();
		while(it != l.end()) { 
			char* op_symbol = std::get_if<char>(&*it);

			if(!op_symbol || *op_symbol != ')') { ++it; continue; }

			std::list<ExprItem> exec_list;
			auto close = it;
			auto open = close;
			bool found = false;
			while(open != l.begin()) {
				--open;
				auto *c = std::get_if<char>(&*open);
				if(!c || *c != '(') continue;
				found = true; break;
			}
			if(!found) throw MissingBracketError("(");

			std::list<ExprItem> group;
			group.splice(group.begin(), l, std::next(open), close);

			it = l.erase(open);
			it = l.erase(it);

			ExprPtr collapsed = collapse(group);
			l.insert(it, ExprItem{std::move(collapsed)});
		}
	}
	
	ExprPtr generate_expr(const std::string& s) {
		auto tokens = tokenize(s);
		std::list<ExprItem> l;
		for(const auto& t: tokens) {
			if(t.t == TokenType::Number) {
				l.push_back(std::make_unique<Literal>(atoi(t.val.c_str())));
			}else if(t.t == TokenType::Bracket || t.t == TokenType::Operation || t.t == TokenType::Assign) {
				l.push_back(t.val[0]);
			}
		}

		resolve_brackets(l);
		
		return collapse(l);
	}
}