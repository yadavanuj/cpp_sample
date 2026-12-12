#pragma once

namespace sample {

/**
 * @brief Basic arithmetic operations used to verify multi-file compilation,
 *        unit testing, and debugger stepping/exception handling.
 */
class Calculator {
public:
    double add(double a, double b) const;
    double subtract(double a, double b) const;
    double multiply(double a, double b) const;

    /**
     * @brief Divides a by b.
     * @throws std::invalid_argument if b is zero.
     */
    double divide(double a, double b) const;
};

} // namespace sample
