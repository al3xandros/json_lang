#include <cassert>
#include "JSONBoolean.h"
#include "json_utils.h"
#include "JSONObject.h"
#include "JSONArray.h"

int JSONBoolean::size() const { return 1; }

bool JSONBoolean::isEmpty() const { return false; }

bool JSONBoolean::hasKey(std::string key) const {
    return false;
}

std::string JSONBoolean::getType() const { return "boolean"; }

std::string JSONBoolean::repr() const {
    return std::string((this->value) ? "true" : "false");
}

OPERATOR_METHOD_SUBC_ERROR(+, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(-, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(*, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(/, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(%, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(>=, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(>, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(<=, JSONBoolean)
OPERATOR_METHOD_SUBC_ERROR(<, JSONBoolean)

OPERATOR_METHOD_SUBC_IMPL(&&, JSONBoolean) {
    return *(new JSONBoolean(this->value && other.value));
}

OPERATOR_METHOD_SUBC_IMPL(||, JSONBoolean) {
    return *(new JSONBoolean(this->value || other.value));
}

OPERATOR_METHOD_SUBC_IMPL(!=, JSONBoolean) {
    return *(new JSONBoolean(this->value != other.value));

}

OPERATOR_METHOD_SUBC_IMPL(==, JSONBoolean) {
    return *(new JSONBoolean(this->value == other.value));
}

bool JSONBoolean::to_bool() { return this->value; }

JSONValue& JSONBoolean::operator!() {
    return *(new JSONBoolean(!this->value));

}

OPERATOR_METHOD_CUSTOM_ERROR([], JSONBoolean, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONBoolean, std::vector<JSONValue*>&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONBoolean, int)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONBoolean, std::string )

OPERATOR_METHOD_CUSTOM_ERROR(|=, JSONBoolean, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR(+=, JSONBoolean, JSONValue&)

JSONValue &JSONBoolean::operator~() {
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

JSONValue &JSONBoolean::clone() {
    return *(new JSONBoolean(this->value));
}
