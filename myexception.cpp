#include "myexception.hpp"
#include <iostream>
MyException::MyException() : message_("Неизвестная ошибка") {
    std::cout << "MyException: конструктор по умолчанию\n";
}
MyException::MyException(const std::string& message) : message_(message) {
    std::cout << "MyException: конструктор с параметрами\n";
}
MyException::MyException(const MyException& other) : std::exception(other), message_(other.message_) {
    std::cout << "MyException: конструктор копирования\n";
}
MyException::~MyException() { std::cout << "MyException: деструктор\n"; }
const char* MyException::what() const noexcept { return message_.c_str(); }
