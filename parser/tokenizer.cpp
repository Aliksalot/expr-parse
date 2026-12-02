#include"tokenizer.h"
#include"../util/sutil.h"
#include"../util/exception.h"

#include<iostream>

namespace hw1 {

	bool is_valid_word(const std::string& w) {
		return !w.empty() && !(w[0] >= '0' && w[0] <= '9') && is_alnum(w);
	}

	std::vector<std::string> wordify(const std::string& s) {
		std::vector<std::string> words;
		std::string word;
		for(char c: s) {
			if(is_contained_in(c, consumables)) {
				if(!word.empty()) {
					words.push_back(word);
					word.clear();
				}
				words.push_back(std::string(1, c));
			}else if(is_contained_in(c, delims)) {
				if(!word.empty()) {
					words.push_back(word);
					word.clear();
				}
			}else {
				word += c;
			}
		}
		if(!word.empty()) {
			words.push_back(word);
		}
		return words;
	}
	std::vector<Token> tokenize(const std::string& s) {
		std::vector<Token> tl;
		auto words = wordify(s);

		for(const auto& w_: words) {
			auto w = strim(w_);
			if(w.length() == 0) continue;

			if(w.length() == 1) {
				bool matched = false;
				switch(w[0]) {
					case '+': case '-': case '*': case '/': case '^': 
						tl.push_back(Token{ TokenType::Operation, std::string(1, w[0])});
						continue;
					case '=':
						tl.push_back(Token{ TokenType::Assign, std::string(1, w[0])});
						continue;
					case '(': case ')':
						tl.push_back(Token{ TokenType::Bracket, std::string(1, w[0])});
						continue;
				}
			}
			
			if(isnumeric(w)){
				tl.push_back(Token{ TokenType::Number, w });
			}else if(is_valid_word(w)) {
				tl.push_back(Token{ TokenType::Word, w });
			}else {
				throw InvalidWordError(w);
			}
		}
		return tl;
	}
}