#include<string>
#include<iostream>

#include"./parser/parser.h"
#include"./parser/tokenizer.h"
#include"./expression.h"

using namespace hw1;

int main() {

	Parser p;
	while(true) {
		std::string str;
		std::getline(std::cin, str);
		auto r = p.next_expr(str).generate();
		auto tokens = tokenize(str);
		for(auto t: tokens)
			std::cout << stringify_token(t.t) << " " << t.val << '\n';
		std::cout << "result: " << r->evaluate() << std::endl;
	}
}
