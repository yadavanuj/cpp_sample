#pragma once

#include <string>

namespace sample {

/**
 * @brief Formats arithmetic expressions and summary banners for console output.
 */
std::string format_equation(const std::string& op_symbol, double lhs, double rhs, double result);

/**
 * @brief Builds a greeting/status banner for the sample application.
 */
std::string format_banner(const std::string& project_name);

} // namespace sample
