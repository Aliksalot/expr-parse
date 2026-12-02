#include <stdexcept>
#include <string>

namespace hw1 {

	class ParseError : public std::runtime_error {
	public:
	    ParseError(std::string msg) : runtime_error(msg) { };
	};

	class UnknownBinaryOperation: public ParseError {
	public:
		UnknownBinaryOperation(const std::string& op) :
			ParseError("Unknown binary operation: '" + op + "'") { };
		const std::string op() const { return op_; } ;
	private:
		std::string op_;
	};

	class UnknownUniaryOperation: public ParseError {
		UnknownUniaryOperation(const std::string& op) :
			ParseError("Unknown uniary operation: '" + op + "'") { }
		const std::string op() const { return op_; };
	private:
		std::string op_;
	};
	class InvalidWordError: public ParseError {
	public:
		InvalidWordError(const std::string& word) :
			ParseError("Invalid word: " + word), word_(word) { }
		const std::string word() const { return word_; };
	private:
		std::string word_;
	};
	class MissingBracketError: public ParseError {
	public:
		MissingBracketError(const std::string& bracket) :
			ParseError("Expected " + bracket) { }
	
	};
	class BadExpression: public ParseError {
	public:
		BadExpression() :
			ParseError("Bad expression") { }
		BadExpression(const std::string& msg) :
			ParseError("Bad expression: " + msg) { }
	};


}
