#ifndef JSONEXCEPTION_H
#define JSONEXCEPTION_H

#include <string>

class JSONException : public std::exception {
    std::string msg;

  public:
    JSONException() = default;
    JSONException(std::string _msg) : msg(_msg) {};
    JSONException(std::string op, std::string t1, std::string t2) {
        msg = "invalid operation '" + op + "' of types '" + t1 + "' and '" + t2 + "'";
    };
    const char* what() const throw()
    {
        return msg.c_str();
    }
};

#endif // JSONEXCEPTION_H
