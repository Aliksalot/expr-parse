#pragma once

#include<string>
#include<vector>

namespace hw1 {
	constexpr const char* delims = " \n\t";
	constexpr const char* consumables = "!@#$%^&*()/+=-*";
	enum class TokenType {
		Number,
		Word,
		Bracket,
		Operation,
		Assign
	};
	constexpr const char* stringify_token(TokenType t) {
		switch(t) {
			case TokenType::Number: return "Number";
			case TokenType::Word: return "Word";
			case TokenType::Bracket: return "Bracket";
			case TokenType::Operation: return "Operation";
			case TokenType::Assign: return "Assign";
		}
		throw "unreachable";
	}
	struct Token {
		TokenType t;
		std::string val;
	};
	bool isValidWord(const std::string& w);
	std::vector<std::string> wordify(const std::string& s);
	std::vector<Token> tokenize(const std::string& s);

	inline constexpr bool is_contained_in(char c, const char* place) {
		for(const char* p = place; *p != '\0'; p ++) if(*p == c) return true;
		return false;
	}

	bool is_valid_word(const std::string& w);

}
