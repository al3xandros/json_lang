#ifndef JSONVALUE_H
#define JSONVALUE_H
#include <vector>
#include <string>
#include "json_utils.h"

class JSONValue {
  public:
    JSONValue* parent = nullptr;
    JSONValue& getParent();

    virtual int size() const = 0;
    virtual bool isEmpty() const = 0;
    virtual bool hasKey(std::string key) const = 0;
    virtual std::string getType() const = 0;
    virtual std::string repr() const = 0;
    virtual JSONValue& clone();

    std::vector<JSONValue*>& operator,(JSONValue& other);
    friend std::vector<JSONValue*>& operator,(std::vector<JSONValue*>&left,JSONValue& right);
    friend std::ostream& operator,(std::ostream& stream, JSONValue& value);

    OVERLOAD_OPERATOR_SUBC_DEFINE(+);
    OVERLOAD_OPERATOR_SUBC_DEFINE(-);
    OVERLOAD_OPERATOR_SUBC_DEFINE(*);
    OVERLOAD_OPERATOR_SUBC_DEFINE(/);
    OVERLOAD_OPERATOR_SUBC_DEFINE(%);
    OVERLOAD_OPERATOR_SUBC_DEFINE(>=);
    OVERLOAD_OPERATOR_SUBC_DEFINE(>);
    OVERLOAD_OPERATOR_SUBC_DEFINE(<=);
    OVERLOAD_OPERATOR_SUBC_DEFINE(<);
    OVERLOAD_OPERATOR_SUBC_DEFINE(||);
    OVERLOAD_OPERATOR_SUBC_DEFINE(&&);
    OVERLOAD_OPERATOR_SUBC_DEFINE(==);
    OVERLOAD_OPERATOR_SUBC_DEFINE(!=);

    OVERLOAD_OPERATOR_CUSTOM_DEFINE([], JSONValue&);
    OVERLOAD_OPERATOR_CUSTOM_DEFINE([], std::vector<JSONValue*>&)
    OVERLOAD_OPERATOR_CUSTOM_DEFINE([], int)
    OVERLOAD_OPERATOR_CUSTOM_DEFINE([], std::string )

    OVERLOAD_OPERATOR_CUSTOM_DEFINE(|=, JSONValue&); // ASSIGN
    OVERLOAD_OPERATOR_CUSTOM_DEFINE(+=, JSONValue&);
    JSONValue& operator ~ ();;


    JSONValue& operator!();
};

#endif // JSONVALUE_H
