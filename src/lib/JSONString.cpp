#include <iostream>
#include <cassert>
#include "JSONString.h"
#include "JSONBoolean.h"
#include "JSONException.h"
#include "JSONArray.h"
#include "JSONObject.h"


JSONString::JSONString() { value = ""; }

int JSONString::size() const { return 1; }

bool JSONString::isEmpty() const { return false; }

bool JSONString::hasKey(std::string _) const {
    return false;
}

std::string JSONString::getType() const { return "string"; }

std::string JSONString::repr() const {
    return "\"" + this->value + "\"";
}
OPERATOR_METHOD_SUBC_IMPL(+, JSONString)  {
    return *(new JSONString(this->value + other.value));
}

OPERATOR_METHOD_SUBC_ERROR(-, JSONString)
OPERATOR_METHOD_SUBC_ERROR(*, JSONString)
OPERATOR_METHOD_SUBC_ERROR(/, JSONString)
OPERATOR_METHOD_SUBC_ERROR(%, JSONString)
OPERATOR_METHOD_SUBC_ERROR(>=, JSONString)
OPERATOR_METHOD_SUBC_ERROR(>, JSONString)
OPERATOR_METHOD_SUBC_ERROR(<=, JSONString)
OPERATOR_METHOD_SUBC_ERROR(<, JSONString)
OPERATOR_METHOD_SUBC_ERROR(&&, JSONString)
OPERATOR_METHOD_SUBC_ERROR(||, JSONString)

JSONValue &JSONString::operator!() {
    throw JSONException("Invalid operations '" + std::string("!") + "' for type: " + this->getType());
}

OPERATOR_METHOD_SUBC_IMPL(==, JSONString)  {
    return (*(new JSONBoolean(this->value == other.value)));
}
OPERATOR_METHOD_SUBC_IMPL(!=, JSONString)  {
    return (*(new JSONBoolean(this->value != other.value)));
}

OPERATOR_METHOD_CUSTOM_ERROR([], JSONString, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONString, std::vector<JSONValue*>&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONString, int)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONString, std::string )

OPERATOR_METHOD_CUSTOM_ERROR(|=, JSONString, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR(+=, JSONString, JSONValue&);

JSONValue &JSONString::operator~() {
        if (this->parent == nullptr) {
        throw JSONException("cant erase from an " + this->getType());
    }
    if (this->parent->getType() == "array") {
        JSONArray* tmp = dynamic_cast<JSONArray*>(this->parent);
        tmp->eraseLastAccessed();
    } else if (this->parent->getType() == "object") {
        JSONObject* tmp = dynamic_cast<JSONObject*>(this->parent);
        tmp->eraseLastAccessed();
    } else {
        assert(false);
    }
    return *this;
}

JSONValue &JSONString::clone() {
    return *(new JSONString(this->value));
}
