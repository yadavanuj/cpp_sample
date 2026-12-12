#include "calculator.hpp"
#include "formatter.hpp"

#include <iostream>
#include <stdexcept>
#include <string>

int main(int argc, char* argv[]) {
    sample::Calculator calc;

    std::cout << sample::format_banner("CMakeMultiFileSample") << "\n";

    double x = 12.0;
    double y = 4.0;

    if (argc == 3) {
        try {
            x = std::stod(argv[1]);
            y = std::stod(argv[2]);
        } catch (const std::exception& ex) {
            std::cerr << "Invalid numeric arguments: " << ex.what() << "\n";
            return 1;
        }
    }

    // Good lines for setting breakpoints during debug verification
    const double sum = calc.add(x, y);
    const double diff = calc.subtract(x, y);
    const double prod = calc.multiply(x, y);

    std::cout << sample::format_equation("+", x, y, sum) << "\n";
    std::cout << sample::format_equation("-", x, y, diff) << "\n";
    std::cout << sample::format_equation("*", x, y, prod) << "\n";

    try {
        const double quot = calc.divide(x, y);
        std::cout << sample::format_equation("/", x, y, quot) << "\n";
    } catch (const std::invalid_argument& ex) {
        std::cerr << "Handled error: " << ex.what() << "\n";
        return 1;
    }

    return 0;
}
