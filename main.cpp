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
		p.next_expr(str);
		auto tokens = tokenize(str);
		for(auto t: tokens)
			std::cout << stringify_token(t.t) << " " << t.val << '\n';
    auto r = p.evaluate_first();
    if(r.has_value()) {
      std::cout << r.value().var_name << ": " << r.value().value << std::endl;
    }else {
      std::cout << "yok" << std::endl;
    }
    //p.dump_env();
	}
}
