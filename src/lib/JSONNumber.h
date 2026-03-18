#ifndef JSONNUMBER_H
#define JSONNUMBER_H

#include "JSONBoolean.h"
#include "JSONException.h"
#include "JSONValue.h"
#include "json_utils.h"

class JSONNumber : public JSONValue {
  private:
    double value;
    bool isInt = false;
    JSONNumber(double _value, bool _isInt) : value(_value), isInt(_isInt) {
        if (isInt) {
            value = (int)value;
        }
    };

  public:
    JSONNumber(double _value) : value(_value) {};
    JSONNumber(int _value) : value(_value), isInt(true) {};

    int size() const override;
    bool isEmpty() const override;
    bool hasKey(std::string key) const override;
    std::string getType() const override;
    std::string repr() const override;
    JSONValue & clone() override;

    OPERATOR_METHOD_SUBC_DEFINE(+, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(-, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(*, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(/, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(%, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(>=, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(>, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(<=, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(<, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(&&, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(||, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(==, JSONNumber);
    OPERATOR_METHOD_SUBC_DEFINE(!=, JSONNumber);
    JSONValue& operator!();

    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNumber, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNumber, std::vector<JSONValue*>&);
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNumber, int);
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNumber, std::string);

    OPERATOR_METHOD_CUSTOM_DEFINE(|=, JSONNumber, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE(+=, JSONNumber, JSONValue&);
    JSONValue& operator~();
};

#endif // JSONNUMBER_H
