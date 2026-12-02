#pragma once

#include<functional>
#include<map>
#include<cmath>
#include<array>

namespace hw1 {

    using BinOpFunc = std::function<int(int, int)>;

    enum class OpLevel {
        Add, Mult, Pow
    };
    constexpr const std::array<OpLevel, 3> op_levels = {
	    OpLevel::Pow, OpLevel::Mult, OpLevel::Add 
    };

    enum class OpAssoc {
        Left, Right
    };

    class BinOp {
    public: 
        BinOp(char symbol, OpLevel ol, BinOpFunc op):
            symbol_(symbol), ol_(ol), exec(op) { }
        
        char symbol() const { return symbol_; }
        OpLevel level() const { return ol_; }

        const BinOpFunc exec;
    private:
        OpAssoc assoc_;
        OpLevel ol_;
        char symbol_;
    };
    
    class BinOpReg {
    public:
        static const BinOpReg& instance() {
            static const BinOpReg reg;
            return reg;
        }
        const BinOp* find(char symbol) const {
            auto it = ops_.find(symbol);
            return it == ops_.end() ? nullptr : &it->second;
        }

        std::vector<const BinOp*> level(OpLevel ol) const {
            std::vector<const BinOp*> r;
            for(const auto& e: ops_) {
                if(e.second.level() == ol) {
                    r.push_back(&e.second);
                }
            }
            return r;
        }
        OpAssoc assoc(OpLevel ol) const {
            switch(ol) {
                case OpLevel::Add: return OpAssoc::Left;
                case OpLevel::Mult: return OpAssoc::Left;
                case OpLevel::Pow: return OpAssoc::Right;
            }
            throw "Unreachable";
        }
    private:
        BinOpReg() {
            add(BinOp('+', OpLevel::Add, [](int a, int b){ return a + b; }));
            add(BinOp('-', OpLevel::Add, [](int a, int b){ return a - b; }));
            add(BinOp('/', OpLevel::Mult, [](int a, int b){ return a / b; }));
            add(BinOp('*', OpLevel::Mult, [](int a, int b){ return a * b; }));
            add(BinOp('^', OpLevel::Pow, [](int a, int b){ return std::pow(a,b); }));
        }

        void add(const BinOp& op) { ops_.emplace(op.symbol(), op); }

        std::map<char, BinOp> ops_;
    };
}
