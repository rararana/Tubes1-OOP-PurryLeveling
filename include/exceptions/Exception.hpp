#ifndef EXCEPTION_HPP
#define EXCEPTION_HPP
#include <exception>
// check index out of bound exception where and rapiin exceptions overall
class Exception : public std::exception {
    public:
        virtual const char* what() const noexcept override {
            return "An exception occurred.";
        }
};

class NegativeValueException : public Exception {
    public:
        const char* what() const noexcept override {
            return "Value cannot be negative.";
        }
};
class EmptyValueException : public Exception {
    public:
        const char* what() const noexcept override {
            return "Value cannot be empty.";
        }
};
class OutOfRangeException : public Exception {
    public:
        const char* what() const noexcept override {
            return "Index out of range.";
        }
};

#endif // EXCEPTION_HPP