#pragma once

#include<string>
#include<list>
#include<variant>
#include<utility>
#include"../expression.h"
#include"./env.h"

namespace hw1 {

	using ExprItem = std::variant<ExprPtr, char>;

  struct ExprWithVar {
    std::string var_name;
    ExprPtr expr_ptr;
  };
  
  struct RowEvalResult {
    std::string var_name;
    int value;
  };

	class Parser {
	public:
		Parser() = default;

    void dump_env() const;

    std::optional<RowEvalResult> evaluate_first();

		Parser& next_expr(const std::string& s);
	private:
		std::list<ExprWithVar> exps_;
		Env env_;
		
		static void collapse_op(std::list<ExprItem>& l, const Op& op);
		static void collapse_ops(std::list<ExprItem>& l, const std::vector<const Op*>& ops);
		static void resolve_brackets(std::list<ExprItem>& l);
    static void collapse_unary_op(std::list<ExprItem>& l, const Op& op);

		static ExprPtr collapse(std::list<ExprItem>& l);
		static std::list<ExprItem>::iterator find_first_op(
				std::list<ExprItem>& l, char sym, bool right);

	};
}
