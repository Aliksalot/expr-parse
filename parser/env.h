#include<map>
#include<string>
#include<optional>

namespace hw1 {
	class Env {
	public:
		Env& set_var(const string& vname, int vval) {
			env[vname] = vval;
			return *this;
		}

		std::optional<int> get_var(const string& vname) {
			auto it = vars.find(vname);
			if(it != vars.end()) return std::nullopt;

			return *it;
		}

	private:
		std::map<std::string, int> vars;
	}
}
