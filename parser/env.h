#pragma once

#include<map>
#include<string>
#include<optional>
#include<iostream>

namespace hw1 {
	class Env {
	public:
		Env& set_var(const std::string& vname, int vval) {
			vars_[vname] = vval;
			return *this;
		}

		std::optional<int> get_var(const std::string& vname) const {
			auto it = vars_.find(vname);
			if(it == vars_.end()) return std::nullopt;

			return it->second;
		}

    void dump() const {
      for(const auto& it: vars_) {
        std::cout << it.first << ": " << it.second << '\n';
      }
    }

	private:
		std::map<std::string, int> vars_;
	};
}
