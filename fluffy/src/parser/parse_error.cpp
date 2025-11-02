#include "parse_error.hpp"
#include <stdexcept>

fluffy::ParseError::ParseError(const std::string& err, int line, std::string where) : 
    std::runtime_error(err), _line(line), _where(std::move(where)) {
}

[[nodiscard]] auto fluffy::ParseError::where() const -> const std::string& {
    return _where;
}

[[nodiscard]] auto fluffy::ParseError::line() const -> int {
    return _line;
}