#ifndef SAVELOAD_EXCEPTION_HPP
#define SAVELOAD_EXCEPTION_HPP

#include <exception>
using namespace std;

class FailedOpenFile : public exception {
    private:
        const string filePath;
    public:
        FailedOpenFile(string file) : filePath(file) {}
        string getFileName() const {
            return filePath;
        }
        const char* what() const noexcept override {
            return "Failed to open file: ";
        }
};

#endif  // !SAVELOAD_EXCEPTION_HPP