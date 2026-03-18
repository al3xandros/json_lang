#ifndef JSONARRAY_H
#define JSONARRAY_H

#include "JSONValue.h"
#include "json_utils.h"
#include <string>
#include <vector>

class JSONArray : public JSONValue {

  private:
    std::vector<JSONValue*> values;
    int last_accessed = -1;

  public:
    int getLastAccessed() {
        int t = this->last_accessed;
        this->last_accessed = -1;
        return t;
    }

    int size() const override;
    bool isEmpty() const override;
    bool hasKey(std::string key) const override;
    std::string getType() const override;
    std::string repr() const override;
    JSONValue & clone() override;


    OPERATOR_METHOD_SUBC_DEFINE(+, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(-, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(*, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(/, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(%, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(>=, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(>, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(<=, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(<, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(&&, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(||, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(==, JSONArray);
    OPERATOR_METHOD_SUBC_DEFINE(!=, JSONArray);
    JSONValue& operator!();

    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONArray, JSONValue&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONArray, std::vector<JSONValue*>&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONArray, int)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONArray, std::string)

    OPERATOR_METHOD_CUSTOM_DEFINE(|=, JSONArray, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE(+=, JSONArray, JSONValue&);
    void eraseLastAccessed();
    JSONValue& operator~();
};

#endif // JSONARRAY_H
