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



}
