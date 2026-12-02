#pragma once

#include"parser/binop.h"
#include<string>
#include<memory>
#include<variant>
#include<list>
#include<vector>

namespace hw1 {

	class Expr {
	public:
		virtual int evaluate() const = 0;
		virtual std::unique_ptr<Expr> clone() const = 0;

		virtual ~Expr() = default;
	};

	using ExprPtr = std::unique_ptr<Expr>;

	class Literal: public Expr {
	private:
		int val;
	public:
		Literal(int val);
		int evaluate() const override;
		ExprPtr clone() const override;
	};
	class Unary: public Expr {
	private:
		char op_;
		ExprPtr expr_;
	public:
		Unary(char op, const Expr& expr);
		int evaluate() const override;
		ExprPtr clone() const override;
	};
	class Binary: public Expr {
	private:
		char op_;
		ExprPtr lexpr_, rexpr_;
	public:
		Binary(char op, const Expr& lexpr, const Expr& rexpr);
		int evaluate() const override;
		ExprPtr clone() const override;
	};

}
