#ifndef JSONSTRING_H
#define JSONSTRING_H

#include "JSONBoolean.h"
#include "JSONValue.h"
#include "json_utils.h"
#include <string>

class JSONString : public JSONValue {
  private:
    std::string value;

  public:
    JSONString();

    explicit JSONString(std::string _str) : value(std::move(_str)) {}

    int size() const override;
    bool isEmpty() const override;
    bool hasKey(std::string key) const override;
    std::string getType() const override;
    std::string repr() const override;
    JSONValue & clone() override;

    OPERATOR_METHOD_SUBC_DEFINE(+, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(-, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(*, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(/, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(%, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(>=, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(>, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(<=, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(<, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(&&, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(||, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(==, JSONString);
    OPERATOR_METHOD_SUBC_DEFINE(!=, JSONString);

    JSONValue &operator!();


    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONString, JSONValue&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONString, std::vector<JSONValue*>&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONString, int)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONObject, std::string)

    OPERATOR_METHOD_CUSTOM_DEFINE(|=, JSONString, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE(+=, JSONString, JSONValue&);
    JSONValue& operator~();


};

#endif // JSONSTRING_H
