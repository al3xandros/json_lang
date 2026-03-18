#ifndef JSONBOOLEAN_H
#define JSONBOOLEAN_H

#include "JSONValue.h"
#include "json_utils.h"

class JSONBoolean : public JSONValue {
    bool value;

  public:
    JSONBoolean(bool _value) : value(_value) {};

    int size() const override;
    bool isEmpty() const override;
    bool hasKey(std::string key) const override;
    std::string getType() const override;
    std::string repr() const override;
    JSONValue & clone() override;

    bool to_bool();

    OPERATOR_METHOD_SUBC_DEFINE(+, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(-, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(*, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(/, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(%, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(>=, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(>, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(<=, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(<, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(&&, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(||, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(==, JSONBoolean);
    OPERATOR_METHOD_SUBC_DEFINE(!=, JSONBoolean);
    JSONValue& operator!();

    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONBoolean, JSONValue&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONBoolean, std::vector<JSONValue*>&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONBoolean, int)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONBoolean, std::string)

    OPERATOR_METHOD_CUSTOM_DEFINE(|=, JSONBoolean, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE(+=, JSONBoolean, JSONValue&);
    JSONValue& operator~();

};

#endif // JSONBOOLEAN_H
