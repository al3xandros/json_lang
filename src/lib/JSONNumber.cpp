#include "JSONNumber.h"
#include "JSONBoolean.h"
#include "JSONObject.h"
#include "JSONArray.h"
#include <cmath>
#include <iostream>
#include <cassert>

int JSONNumber::size() const { return 1; }

bool JSONNumber::isEmpty() const { return false; }

bool JSONNumber::hasKey(std::string) const {
    return false;
}

std::string JSONNumber::getType() const { return "number"; }

std::string JSONNumber::repr() const {
    if (isInt) {
        int t;
        t = static_cast<int>(floor(this->value));
        return std::to_string(t);
    } else {
        return std::to_string(this->value);
    }
}

OPERATOR_METHOD_SUBC_IMPL(+, JSONNumber) {
    return *(new JSONNumber(this->value + other.value, this->isInt && other.isInt));

}

OPERATOR_METHOD_SUBC_IMPL(-, JSONNumber) {
    return *(new JSONNumber(this->value - other.value, this->isInt && other.isInt));
}

OPERATOR_METHOD_SUBC_IMPL(*, JSONNumber) {
    return *(new JSONNumber(this->value * other.value, this->isInt && other.isInt));
}

OPERATOR_METHOD_SUBC_IMPL(/, JSONNumber) {
    if (other.value == 0) {
        throw JSONException("Division by zero error\n");
    }
    return *(new JSONNumber(this->value / other.value, this->isInt && other.isInt));
}


OPERATOR_METHOD_SUBC_IMPL(%, JSONNumber) {
    if (((int)other.value) == 0) {
        throw JSONException("Division by zero error\n");
    }
    int t1, t2;
    t1 = static_cast<int>(floor(this->value));
    t2 = static_cast<int>(floor(other.value));
    return *(new JSONNumber(t1 % t2, true));
}

OPERATOR_METHOD_SUBC_IMPL(>, JSONNumber) {
    return (*(new JSONBoolean(this->value > other.value)));
}

OPERATOR_METHOD_SUBC_IMPL(>=, JSONNumber) {
    return (*(new JSONBoolean(this->value >= other.value)));
}

OPERATOR_METHOD_SUBC_IMPL(<, JSONNumber) {
    return (*(new JSONBoolean(this->value < other.value)));
}

OPERATOR_METHOD_SUBC_IMPL(<=, JSONNumber) {
    return (*(new JSONBoolean(this->value <= other.value)));
}

OPERATOR_METHOD_SUBC_ERROR(&&, JSONNumber);
OPERATOR_METHOD_SUBC_ERROR(||, JSONNumber);

OPERATOR_METHOD_SUBC_IMPL(==, JSONNumber) {
    return (*(new JSONBoolean(this->value == other.value)));
}

OPERATOR_METHOD_SUBC_IMPL(!=, JSONNumber) {
    return (*(new JSONBoolean(this->value != other.value)));
}

JSONValue& JSONNumber::operator!() {
    throw JSONException("Invalid operations '" + std::string("||") +
                        "' for type: " + this->getType());
}

OPERATOR_METHOD_CUSTOM_ERROR([], JSONNumber, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONNumber, std::vector<JSONValue*>&)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONNumber, int)
OPERATOR_METHOD_CUSTOM_ERROR([], JSONNumber, std::string )

OPERATOR_METHOD_CUSTOM_ERROR(|=, JSONNumber, JSONValue&)
OPERATOR_METHOD_CUSTOM_ERROR(+=, JSONNumber, JSONValue&);

JSONValue &JSONNumber::operator~() {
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

JSONValue &JSONNumber::clone() {
    return *(new JSONNumber(this->value, this->isInt));
}
