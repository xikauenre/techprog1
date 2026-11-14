#include "input.hpp"
#include "myexception.hpp"
#include <iostream>
#include <sstream>
#include <cmath>
void validateText(const std::string& value, const std::string& label) {
    if (value.find_first_not_of(" \t\r\n") == std::string::npos || value.find_first_of("\r\n") != std::string::npos)
        throw MyException(label + ": требуется непустая строка без переноса");
}
void validatePositive(double value, const std::string& label) {
    if (!std::isfinite(value) || value <= 0) throw MyException(label + ": значение должно быть положительным");
}
void validateNonnegative(double value, const std::string& label) {
    if (!std::isfinite(value) || value < 0) throw MyException(label + ": значение не может быть отрицательным");
}
std::string readText(std::istream& in, const std::string& label) {
    if (&in == &std::cin) std::cout << label << ": ";
    std::string value;
    if (!std::getline(in, value)) throw MyException("Не удалось прочитать: " + label);
    if (!value.empty() && value.back() == '\r') value.pop_back();
    validateText(value, label);
    return value;
}
int readInt(std::istream& in, const std::string& label) {
    std::istringstream line(readText(in, label));
    int value; char extra;
    if (!(line >> value) || (line >> extra)) throw MyException(label + ": введите целое число");
    return value;
}
double readDouble(std::istream& in, const std::string& label) {
    std::istringstream line(readText(in, label));
    double value; char extra;
    if (!(line >> value) || (line >> extra) || !std::isfinite(value))
        throw MyException(label + ": введите число (дробная часть через точку)");
    return value;
}
