#include<iostream>
#include<optional>

#include"./tokenizer.h"
#include"./parser.h"
#include"../util/exception.h"

namespace hw1{

  void Parser::resolve_functions(std::list<ExprItem>& l) {

  }

	void Parser::resolve_brackets(std::list<ExprItem>& l) {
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

	Parser& Parser::next_expr(const std::string& s) {
		auto tokens = tokenize(s);

		std::list<ExprItem> l;

		// Every line begins with setting a variable

		if(tokens.size() < 3) throw BadExpression("Expected <var> = <expression>");

		Token var_name = tokens[0];

		if(var_name.t != TokenType::Word || tokens[1].t != TokenType::Assign) 
			throw BadExpression("Expected <var> = <expression>");

		for(auto it = tokens.begin() + 2; it != tokens.end(); it ++) {
			Token t = *it;
      if(t.t == TokenType::Word) {
        l.push_back(std::make_unique<Var>(t.val));
      }else if(t.t == TokenType::Number) {
				l.push_back(std::make_unique<Literal>(atoi(t.val.c_str())));
			}else if(t.t == TokenType::Bracket ||
				t.t == TokenType::Operation ||
				t.t == TokenType::Assign) {
				l.push_back(t.val[0]);
			}
		}
		resolve_brackets(l);

		exps_.push_back({var_name.val, collapse(l)});
		
		return *this;
	}


  std::optional<RowEvalResult> Parser::evaluate_first() {
    //TODO Vij claude chat-a
    auto expr = ExprWithVar{
      exps_.front().var_name,
      std::move(exps_.front().expr_ptr)};

    exps_.erase(exps_.begin());

    EvalResult eval_result = expr.expr_ptr->evaluate(env_);

    if(eval_result.has_value()) {
      auto res_value = eval_result.value();
      env_.set_var(expr.var_name, res_value);
      auto new_pair = RowEvalResult{expr.var_name, res_value};

      return new_pair;
    }
    
    exps_.push_back(ExprWithVar{ 
        std::move(expr.var_name),
        std::move(expr.expr_ptr) });
    return std::nullopt;
	}

  void Parser::dump_env() const {
    env_.dump();
  }
	
	void Parser::collapse_op(std::list<ExprItem>& l, const Op& op) {
		const bool right =
			OpReg::instance().assoc(op.level()) == OpAssoc::Right;

		while(true) {
			auto found_symbol = find_first_op(l, op.symbol(), right);

			if(found_symbol == l.end()) break;

			if(found_symbol == l.begin() || std::next(found_symbol) == l.end()) {
				throw BadExpression();
			}

			auto left = std::prev(found_symbol);
			auto right = std::next(found_symbol);
			auto* lexpr = std::get_if<ExprPtr>(&*left);
			auto* rexpr = std::get_if<ExprPtr>(&*right);

			if (!lexpr || !rexpr) throw BadExpression();
			ExprPtr new_expr = std::make_unique<Binary>(
					op.symbol(), **lexpr, **rexpr);
			auto pos = l.erase(left, std::next(right));
			l.insert(pos, ExprItem{std::move(new_expr)});
		}

	}
	void Parser::collapse_ops(std::list<ExprItem>& l, const std::vector<const Op*>& ops) {
		for(const auto& op: ops) {
			collapse_op(l, *op);
		}
	}

  void Parser::collapse_unary_op(std::list<ExprItem>& l, const Op& op) {
    auto it = l.end();
    while (it != l.begin()) {
        --it;
        auto* ch = std::get_if<char>(&*it);
        if (!ch || *ch != op.symbol()) continue;

        if (it != l.begin() && std::get_if<ExprPtr>(&*std::prev(it))) continue;

        auto next = std::next(it);
        if (next == l.end()) throw BadExpression("Expected an operand after unary operator");
        auto* operand = std::get_if<ExprPtr>(&*next);
        if (!operand) throw BadExpression("Expected an operand after unary operator");

        ExprPtr node = std::make_unique<Unary>(op.symbol(), **operand);
        auto pos = l.erase(it, std::next(next));
        it = l.insert(pos, ExprItem{std::move(node)});
    }
}

	ExprPtr Parser::collapse(std::list<ExprItem>& l) {
    for(auto op: OpReg::instance().unary()) {
      collapse_unary_op(l, *op);
    }
		for(auto level: op_levels) {
			collapse_ops(l, OpReg::instance().level(level));
		}
		if(l.size() != 1) throw BadExpression();
		auto* e = std::get_if<ExprPtr>(&*l.begin());
		if(!e) throw BadExpression();

		return std::move(*e);
	}

	std::list<ExprItem>::iterator Parser::find_first_op(
			std::list<ExprItem>& l, char sym, bool right) {

		auto target = l.end();
		for(auto it = l.begin(); it != l.end(); it ++) {
			char* op_symbol = std::get_if<char>(&*it);
			if(op_symbol && *op_symbol == sym) {
				target = it;
				if(!right) break;
			}

		}
		
		return target;
	}
}
