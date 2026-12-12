#include "calculator.hpp"
#include "formatter.hpp"

#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

namespace {

bool nearly_equal(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) <= eps;
}

int test_add_sub() {
    sample::Calculator calc;
    if (!nearly_equal(calc.add(2.5, 3.5), 6.0)) {
        std::cerr << "FAIL: add(2.5, 3.5) != 6.0\n";
        return 1;
    }
    if (!nearly_equal(calc.subtract(10.0, 4.25), 5.75)) {
        std::cerr << "FAIL: subtract(10.0, 4.25) != 5.75\n";
        return 1;
    }
    return 0;
}

int test_mul_div() {
    sample::Calculator calc;
    if (!nearly_equal(calc.multiply(3.0, 4.5), 13.5)) {
        std::cerr << "FAIL: multiply(3.0, 4.5) != 13.5\n";
        return 1;
    }
    if (!nearly_equal(calc.divide(9.0, 2.0), 4.5)) {
        std::cerr << "FAIL: divide(9.0, 2.0) != 4.5\n";
        return 1;
    }
    return 0;
}

int test_div_zero() {
    sample::Calculator calc;
    try {
        (void)calc.divide(10.0, 0.0);
        std::cerr << "FAIL: divide(10.0, 0.0) did not throw\n";
        return 1;
    } catch (const std::invalid_argument&) {
        return 0;
    }
}

int test_formatter() {
    const std::string eq = sample::format_equation("+", 1.0, 2.0, 3.0);
    if (eq != "1.00 + 2.00 = 3.00") {
        std::cerr << "FAIL: unexpected equation string: " << eq << "\n";
        return 1;
    }
    const std::string banner = sample::format_banner("Demo");
    if (banner.find("Demo") == std::string::npos) {
        std::cerr << "FAIL: banner missing project name\n";
        return 1;
    }
    return 0;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return test_add_sub() | test_mul_div() | test_div_zero() | test_formatter();
    }

    const std::string test_name = argv[1];
    if (test_name == "add_sub") {
        return test_add_sub();
    }
    if (test_name == "mul_div") {
        return test_mul_div();
    }
    if (test_name == "div_zero") {
        return test_div_zero();
    }
    if (test_name == "formatter") {
        return test_formatter();
    }

    std::cerr << "Unknown test case: " << test_name << "\n";
    return 1;
}
