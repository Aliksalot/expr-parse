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
	EvalResult Literal::evaluate(Env& env) {
		return val;
	};
	std::unique_ptr<Expr> Literal::clone() const {
		return std::make_unique<Literal>(val);
	}
  std::string Literal::to_string() const {
    return std::to_string(val);
  }

	Unary::Unary(char op, const Expr& expr): op_(op), expr_(expr.clone()) { };
	std::unique_ptr<Expr> Unary::clone() const {
		return std::make_unique<Unary>(op_, *expr_);
	}
  std::string Unary::to_string() const {
    return std::string(1, op_) + expr_->to_string();
  }
  EvalResult Unary::evaluate(Env& env) {
		auto op = OpReg::instance().find(op_);
		if(!op) throw UnknownBinaryOperation(std::string(1, op_));

    auto ev_res = expr_->evaluate(env);
    if(ev_res.has_value()) {
      return op->exec(0, ev_res.value()); 
    }

		return std::nullopt;
	};

	Binary::Binary(char op, const Expr& lexpr, const Expr& rexpr) :
		lexpr_(lexpr.clone()), rexpr_(rexpr.clone()), op_(op) { }
	std::unique_ptr<Expr> Binary::clone() const {
		return std::make_unique<Binary>(op_, *lexpr_, *rexpr_);
	}
	EvalResult Binary::evaluate(Env& env) {
		auto op = OpReg::instance().find(op_);
		if(!op) throw UnknownBinaryOperation(std::string(1, op_));

    auto lev_res = lexpr_->evaluate(env);
    auto rev_res = rexpr_->evaluate(env);

    if(lev_res.has_value() && rev_res.has_value()) {
      return op->exec(lev_res.value(), rev_res.value());
    }

    if(lev_res.has_value()) {
      lexpr_ = std::make_unique<Literal>(lev_res.value());
    }

    if(rev_res.has_value()) {
      rexpr_ = std::make_unique<Literal>(rev_res.value());
    }

		return std::nullopt;
	}

  std::string Binary::to_string() const {
    return lexpr_->to_string() + std::string(1, op_) + rexpr_->to_string();
  }

  Var::Var(const std::string& var_name): var_(var_name) { };
  EvalResult Var::evaluate(Env& env) { 
    return env.get_var(var_);
  }

  ExprPtr Var::clone() const {
    return std::make_unique<Var>(var_);
  }

  std::string Var::to_string() const {
    return var_;
  }



}
