#ifndef JSONOBJECT_H
#define JSONOBJECT_H

#include "JSONValue.h"
#include "Pair.h"
#include "json_utils.h"
#include <initializer_list>
#include <string>
#include <unordered_map>
class JSONObject : public JSONValue {
  private:
    std::unordered_map<std::string, JSONValue*> hashmap;

  public:
    std::string last_accessed = std::string("");
    std::string getLastAccessed() {
        std::string t = this->last_accessed;
        this->last_accessed = "";
        return t;
    }
    JSONObject(std::initializer_list<Pair*> pairs) {
        for (auto pair : pairs) {
            if (pair) {
                pair->value->parent = this;
                hashmap[pair->key] = pair->value;
            }
        }
    }
    JSONObject() = default;
    int size() const override;
    bool isEmpty() const override;
    bool hasKey(std::string key) const override;
    std::string getType() const override;
    std::string repr() const override;
    JSONValue & clone() override;

    OPERATOR_METHOD_SUBC_DEFINE(+, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(-, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(*, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(/, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(%, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(>=, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(>, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(<=, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(<, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(&&, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(||, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(==, JSONObject);
    OPERATOR_METHOD_SUBC_DEFINE(!=, JSONObject);
    JSONValue& operator!();

    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONObject, JSONValue&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONObject, std::vector<JSONValue*>&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONObject, int)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONObject, std::string)

    OPERATOR_METHOD_CUSTOM_DEFINE(|=, JSONObject, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE(+=, JSONObject, JSONValue&);
    JSONValue& operator~();
    void eraseLastAccessed();

    friend Pair* operator*=(Pair* self, JSONValue& other);
};

#endif // JSONOBJECT_H
