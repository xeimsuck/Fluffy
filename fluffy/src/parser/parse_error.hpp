#pragma once

#include <stdexcept>

namespace fluffy {

class ParseError final : public std::runtime_error {
public:
	explicit ParseError(const std::string& err, int line, std::string where);

	[[nodiscard]] auto where() const -> const std::string&;
	[[nodiscard]] auto line() const -> int;

private:
	int _line;
	std::string _where;
};

}