#ifndef MYEXCEPTION_HPP
#define MYEXCEPTION_HPP
#include <exception>
#include <string>
class MyException : public std::exception {
private:
    std::string message_;
public:
    MyException();
    explicit MyException(const std::string& message);
    MyException(const MyException& other);
    ~MyException() override;
    const char* what() const noexcept override;
};
#endif
