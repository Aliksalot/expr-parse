#pragma once

#include"parser/env.h"
#include"parser/binop.h"
#include<string>
#include<memory>
#include<variant>
#include<list>
#include<vector>
#include<optional>

namespace hw1 {

  using EvalResult = std::optional<int>;

	class Expr {
	public:
		virtual EvalResult evaluate(Env& env)= 0;
		virtual std::unique_ptr<Expr> clone() const = 0;
    virtual std::string to_string() const = 0;

		virtual ~Expr() = default;
	};

	using ExprPtr = std::unique_ptr<Expr>;

	class Literal: public Expr {
	private:
		int val;
	public:
		Literal(int val);
		EvalResult evaluate(Env& env) override;
		ExprPtr clone() const override;
    std::string to_string() const override;
	};
	class Unary: public Expr {
	private:
		char op_;
		ExprPtr expr_;
	public:
		Unary(char op, const Expr& expr);
		EvalResult evaluate(Env& env) override;
		ExprPtr clone() const override;
    std::string to_string() const override;
	};
	class Binary: public Expr {
	private:
		char op_;
		ExprPtr lexpr_, rexpr_;
	public:
		Binary(char op, const Expr& lexpr, const Expr& rexpr);
		EvalResult evaluate(Env& env) override;
		ExprPtr clone() const override;
    std::string to_string() const override;
	};
  class Var: public Expr {
  private:
    std::string var_;
  public:
    Var(const std::string& var_name);
    EvalResult evaluate(Env& env) override;
    ExprPtr clone() const override;
    std::string to_string() const override;
  };

}
