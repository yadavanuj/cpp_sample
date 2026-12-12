#include "formatter.hpp"

#include <iomanip>
#include <sstream>

namespace sample {

std::string format_equation(const std::string& op_symbol, double lhs, double rhs, double result) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2)
        << lhs << " " << op_symbol << " " << rhs << " = " << result;
    return oss.str();
}

std::string format_banner(const std::string& project_name) {
    return "=== " + project_name + " (CMake + MSVC Multi-File Sample) ===";
}

} // namespace sample
