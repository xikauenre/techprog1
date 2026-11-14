#ifndef INPUT_HPP
#define INPUT_HPP
#include <iosfwd>
#include <string>
std::string readText(std::istream& in, const std::string& label);
int readInt(std::istream& in, const std::string& label);
double readDouble(std::istream& in, const std::string& label);
void validateText(const std::string& value, const std::string& label);
void validatePositive(double value, const std::string& label);
void validateNonnegative(double value, const std::string& label);
#endif
