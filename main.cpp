#include<string>
#include<iostream>

#include"./parser/tokenizer.h"
#include"./expression.h"

using namespace hw1;

int main() {

	while(true) {
		std::string str;
		std::getline(std::cin, str);
		auto tokens = tokenize(str);
		for(auto t: tokens)
			std::cout << stringify_token(t.t) << " " << t.val << '\n';
		std::cout << "result: " << generate_expr(str)->evaluate() << std::endl;
	}
}