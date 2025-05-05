#ifndef SAVELOAD_EXCEPTION_HPP
#define SAVELOAD_EXCEPTION_HPP

#include "Exception.hpp"
using namespace std;

class FailedOpenFile : public Exception {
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

class FolderPathInvalid : public Exception {
    public:
        const char* what() const noexcept override {
            return "Folder path is invalid!";
        }
};
#endif  // !SAVELOAD_EXCEPTION_HPP