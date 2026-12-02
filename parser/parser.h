#pragma once

#include<string>
#include<list>
#include<variant>
#include"../expression.h"

namespace hw1 {

	using ExprItem = std::variant<ExprPtr, char>;

	class Parser {
	public:
		Parser(const std::string& s);

		ExprPtr generate();
	private:
		std::list<ExprItem> l_;
		
		static void collapse_op(std::list<ExprItem>& l, const BinOp& op);
		static void collapse_ops(std::list<ExprItem>& l, const std::vector<const BinOp*>& ops);
		static void resolve_brackets(std::list<ExprItem>& l);

		static ExprPtr collapse(std::list<ExprItem>& l);
		static std::list<ExprItem>::iterator find_first_op(
				std::list<ExprItem>& l, char sym, bool right);

	};
}
