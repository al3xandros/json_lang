#include "JSONValue.h"
#include "JSONArray.h"
#include "JSONBoolean.h"
#include "JSONNull.h"
#include "JSONNumber.h"
#include "JSONObject.h"
#include "JSONString.h"

#include "JSONException.h"
#include "json_utils.h"
#include <cassert>

OVERLOAD_OPERATOR_SUBC(+)
OVERLOAD_OPERATOR_SUBC(-)
OVERLOAD_OPERATOR_SUBC(*)
OVERLOAD_OPERATOR_SUBC(/)
OVERLOAD_OPERATOR_SUBC(%)

OVERLOAD_OPERATOR_SUBC(>=)
OVERLOAD_OPERATOR_SUBC(>)
OVERLOAD_OPERATOR_SUBC(<=)
OVERLOAD_OPERATOR_SUBC(<)

OVERLOAD_OPERATOR_SUBC(&&)
OVERLOAD_OPERATOR_SUBC(||)

OVERLOAD_OPERATOR_SUBC(!=)
OVERLOAD_OPERATOR_SUBC(==)

OVERLOAD_OPERATOR_CUSTOM([], JSONValue&)
OVERLOAD_OPERATOR_CUSTOM([], std::vector<JSONValue*>&)
OVERLOAD_OPERATOR_CUSTOM([], int)
OVERLOAD_OPERATOR_CUSTOM([], std::string)

OVERLOAD_OPERATOR_CUSTOM(|=, JSONValue&)
OVERLOAD_OPERATOR_CUSTOM(+=, JSONValue&)





JSONValue& JSONValue::operator!() {
    if ((*this).getType() == "string") {
        JSONString& left = dynamic_cast<JSONString&>((*this));
        return (left.operator!());
    }
    if ((*this).getType() == "number") {
        JSONNumber& left = dynamic_cast<JSONNumber&>((*this));
        return (left.operator!());
    }
    if ((*this).getType() == "boolean") {
        JSONBoolean& left = dynamic_cast<JSONBoolean&>((*this));
        return (left.operator!());
    }
    if ((*this).getType() == "object") {
        JSONObject& left = dynamic_cast<JSONObject&>((*this));
        return (left.operator!());
    }
    if ((*this).getType() == "array") {
        JSONArray& left = dynamic_cast<JSONArray&>((*this));
        return (left.operator!());
    }
    if ((*this).getType() == "null") {
        JSONNull& left = dynamic_cast<JSONNull&>((*this));
        return (left.operator!());
    }
    std::cout << this->getType() << std::endl;
    assert(false);
};

JSONValue &JSONValue::operator~() {
    if ((*this).getType() == "string") {
        JSONString &left = dynamic_cast<JSONString &>((*this));
        return (left.operator~());
    }
    if ((*this).getType() == "number") {
        JSONNumber &left = dynamic_cast<JSONNumber &>((*this));
        return (left.operator~());
    }
    if ((*this).getType() == "boolean") {
        JSONBoolean &left = dynamic_cast<JSONBoolean &>((*this));
        return (left.operator~());
    }
    if ((*this).getType() == "object") {
        JSONObject &left = dynamic_cast<JSONObject &>((*this));
        return (left.operator~());
    }
    if ((*this).getType() == "array") {
        JSONArray &left = dynamic_cast<JSONArray &>((*this));
        return (left.operator~());
    }
    if ((*this).getType() == "null") {
        JSONNull &left = dynamic_cast<JSONNull &>((*this));
        return (left.operator~());
    }
    std::cout << this->getType() << std::endl;
    assert(false);
};


JSONValue &JSONValue::clone() {
    if ((*this).getType() == "string") {
        JSONString &left = dynamic_cast<JSONString &>((*this));
        return (left.clone());
    }
    if ((*this).getType() == "number") {
        JSONNumber &left = dynamic_cast<JSONNumber &>((*this));
        return (left.clone());
    }
    if ((*this).getType() == "boolean") {
        JSONBoolean &left = dynamic_cast<JSONBoolean &>((*this));
        return (left.clone());
    }
    if ((*this).getType() == "object") {
        JSONObject &left = dynamic_cast<JSONObject &>((*this));
        return (left.clone());
    }
    if ((*this).getType() == "array") {
        JSONArray &left = dynamic_cast<JSONArray &>((*this));
        return (left.clone());
    }
    if ((*this).getType() == "null") {
        JSONNull &left = dynamic_cast<JSONNull &>((*this));
        return (left.clone());
    }
    assert(false);
}


std::ostream& operator,(std::ostream& stream, JSONValue& value) {
    stream << value.repr() << " ";
    return stream;
}

std::vector<JSONValue*>& JSONValue::operator,(JSONValue& other) {
    std::vector<JSONValue*>* result = new std::vector<JSONValue*>();
    result->push_back(this);
    result->push_back(&other);
    return *result;
}

std::vector<JSONValue*>& operator,(std::vector<JSONValue*>& left, JSONValue& right) {
    left.push_back(&right);
    return left;
}

JSONValue &JSONValue::getParent() {
    JSONValue* prev;
    JSONValue* t;
    for (t = this; t != nullptr; t = t->parent) {
        prev = t;
    }
    return *prev;
}
