
#include <cctype>
#include <vector>
#include <string>
#include <sstream>

namespace hw1 {
	inline std::string strim(const std::string& s) {
	    auto l = s.begin();
	    auto r = s.end();

	    while (l != r && std::isspace(static_cast<unsigned char>(*l))) ++l;
	    while (r != l && std::isspace(static_cast<unsigned char>(*(r - 1)))) --r;

	    return std::string(l, r);
	}
	inline bool isnumeric(const std::string& s) {
		int i = 0;

		if(i < s.length() && (s[0] == '+' || s[0] == '-')) ++i;

		bool hasDigits = false;
		bool hasDot = false;
		for(auto c: s) {
			if(c >= '0' && c <= '9') {
				hasDigits = true;
			}else if(c == '.' && !hasDot) {
				hasDot = true;
			}else {
				return false;
			}
		}

		return hasDigits;
	}

	inline constexpr bool is_alnum_char(char c) {
		return (c >= '0' && c <= '9') ||
			(c >= 'a' && c <= 'z') ||
			(c >= 'A' && c <= 'Z');
	}

	inline bool is_alnum(const std::string& s) {
		for(auto c: s) if(!is_alnum_char(c)) return false;
		return true;
	}
}
