#include <cassert>
#include "JSONNull.h"
#include "JSONException.h"
#include "json_utils.h"
#include "JSONArray.h"
#include "JSONObject.h"

int JSONNull::size() const { return 1; };

bool JSONNull::isEmpty() const { return false; };

bool JSONNull::hasKey(std::string key) const {
    return false;
};

std::string JSONNull::getType() const { return "null"; };
std::string JSONNull::repr() const { return "null"; };

OPERATOR_METHOD_SUBC_ERROR(+, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(-, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(*, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(/, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(%, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(>=, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(>, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(<=, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(<, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(&&, JSONNull)
OPERATOR_METHOD_SUBC_ERROR(||, JSONNull)

OPERATOR_METHOD_SUBC_IMPL(==, JSONNull) { return (*(new JSONBoolean(true))); }

OPERATOR_METHOD_SUBC_IMPL(!=, JSONNull) { return (*(new JSONBoolean(false))); }

JSONValue& JSONNull::operator!() {
    throw JSONException("Invalid operations '" + std::string("||") +
                        "' for type: " + this->getType());
}

OPERATOR_METHOD_CUSTOM_ERROR([], JSONNull, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONNull, std::vector<JSONValue*>&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONNull, int)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONNull, std::string )

OPERATOR_METHOD_CUSTOM_ERROR(|=, JSONNull, JSONValue&);
OPERATOR_METHOD_CUSTOM_ERROR(+=, JSONNull, JSONValue&)
JSONValue &JSONNull::operator~() {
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

JSONValue &JSONNull::clone() {
    return *(new JSONNull());
}
