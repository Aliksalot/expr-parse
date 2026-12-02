#include<string>
#include<vector>
#include<map>
#include"../expression.h"

namespace hw1 {
    class Env {
    public:
        void add(const std::string& expr);
        void eval();
    private:
        std::vector<Expr> exps_;
    };
}