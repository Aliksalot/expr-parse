#pragma once

#include<functional>
#include<map>
#include<cmath>
#include<array>

namespace hw1 {

    using OpFunc = std::function<int(int, int)>;

    enum class OpLevel {
        Add, Mult, Pow
    };
    constexpr const std::array<OpLevel, 3> op_levels = {
	    OpLevel::Pow, OpLevel::Mult, OpLevel::Add 
    };

    enum class OpAssoc {
        Left, Right
    };

    class Op {
    public: 
        Op(char symbol, OpLevel ol, OpFunc op, bool unary = false):
            symbol_(symbol), ol_(ol), exec(op), unary_(unary) { }
        
        static Op make_unary(char symbol, OpLevel ol, OpFunc op) {
          return Op(symbol, ol, op, true); }
        
        char symbol() const { return symbol_; }
        OpLevel level() const { return ol_; }
        bool unary() const { return unary_; }

        const OpFunc exec;
    private:
        OpAssoc assoc_;
        OpLevel ol_;
        char symbol_;
        bool unary_;
    };
    
    class OpReg {
    public:
        static const OpReg& instance() {
            static const OpReg reg;
            return reg;
        }
        const Op* find(char symbol) const {
            auto it = ops_.find(symbol);
            return it == ops_.end() ? nullptr : &it->second;
        }

        std::vector<const Op*> level(OpLevel ol) const {
            std::vector<const Op*> r;
            for(const auto& e: ops_) {
                if(e.second.level() == ol) {
                    r.push_back(&e.second);
                }
            }
            return r;
        }

        std::vector<const Op*> unary() const {
            std::vector<const Op*> r;
            for(const auto& e: ops_) {
                if(e.second.unary()) {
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
        OpReg() {
            add(Op::make_unary('+', OpLevel::Add,  [](int a, int b){ return a + b; }));
            add(Op::make_unary('-', OpLevel::Add,  [](int a, int b){ return a - b; }));
            add(Op('/', OpLevel::Mult, [](int a, int b){ return a / b; }));
            add(Op('*', OpLevel::Mult, [](int a, int b){ return a * b; }));
            add(Op('^', OpLevel::Pow,  [](int a, int b){ return std::pow(a,b); }));
        }

        void add(const Op& op) { ops_.emplace(op.symbol(), op); }

        std::map<char, Op> ops_;
    };
}
