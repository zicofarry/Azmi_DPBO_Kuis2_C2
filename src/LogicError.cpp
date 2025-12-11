// LogicError.cpp
#include <stdexcept>
#include <string>
#include <iostream>
#include <sstream>

using namespace std;

/**
 * @brief Custom exception class for specific application logic errors.
 */
class LogicError : public exception {
private:
    string message;
public:
    LogicError(const string& msg) : message(msg) {}
    
    const char* what() const noexcept override {
        return message.c_str();
    }
};

// Utility function for indentation
string getIndent(int indent) {
    string s = "";
    for (int i = 0; i < indent; ++i) s += "    ";
    return s;
}
