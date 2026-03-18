#ifndef JSON_UTILS_H
#define JSON_UTILS_H

#include "JSONException.h"
#include <iostream>


#define OVERLOAD_OPERATOR_SUBC_TYPES(op, l, r, str_t, t)       \
    if (l.getType() == str_t) {            \
        t left  = dynamic_cast< t >(l);  \
        t right = dynamic_cast< t >(r); \
        return (left op right);           \
   }

#define OVERLOAD_OPERATOR_SUBC(_op) \
JSONValue& operator _op (JSONValue& _left, JSONValue& _right) { \
    if (_left.getType() != _right.getType()) { \
        throw JSONException(#_op, _left.getType(), _right.getType()); \
    } \
    OVERLOAD_OPERATOR_SUBC_TYPES(_op, _left, _right, "string",  JSONString&)  \
    OVERLOAD_OPERATOR_SUBC_TYPES(_op, _left, _right, "number",  JSONNumber&)  \
    OVERLOAD_OPERATOR_SUBC_TYPES(_op, _left, _right, "boolean", JSONBoolean&) \
    OVERLOAD_OPERATOR_SUBC_TYPES(_op, _left, _right, "object",  JSONObject&)  \
    OVERLOAD_OPERATOR_SUBC_TYPES(_op, _left, _right, "array",   JSONArray&)   \
    OVERLOAD_OPERATOR_SUBC_TYPES(_op, _left, _right, "null",    JSONNull&)    \
    std::cout << _left.getType() << "  " << _right.getType() << std::endl;    \
    /* operator: #_op */  \
    assert(false); \
};

#define OVERLOAD_OPERATOR_SUBC_DEFINE(op) \
    friend JSONValue& operator op (JSONValue& _left, JSONValue& _right);

#define OPERATOR_METHOD_SUBC_DEFINE(op, cls) \
    JSONValue& operator op ( cls & other);

#define OPERATOR_METHOD_SUBC_IMPL(op, cls ) JSONValue& cls :: operator op ( cls & other )

#define OPERATOR_METHOD_SUBC_ERROR(op, cls ) \
JSONValue& cls :: operator op ( cls & other ) { \
    throw  JSONException("Invalid operations '" + std::string(#op) + "' for type: " + this->getType()); \
}

// ---------------------------------------

#define OVERLOAD_OPERATOR_CUSTOM_TYPES(op, l, r, str_t, t)       \
    if (l.getType() == str_t) {            \
        t left  = dynamic_cast< t >(l);  \
        return (left . operator op (r));           \
   }

#define OVERLOAD_OPERATOR_CUSTOM(_op, arg_cls) \
JSONValue& JSONValue::operator _op ( arg_cls _right) { \
    OVERLOAD_OPERATOR_CUSTOM_TYPES(_op, (*this), _right, "string",  JSONString&)  \
    OVERLOAD_OPERATOR_CUSTOM_TYPES(_op, (*this), _right, "number",  JSONNumber&)  \
    OVERLOAD_OPERATOR_CUSTOM_TYPES(_op, (*this), _right, "boolean", JSONBoolean&) \
    OVERLOAD_OPERATOR_CUSTOM_TYPES(_op, (*this), _right, "object",  JSONObject&)  \
    OVERLOAD_OPERATOR_CUSTOM_TYPES(_op, (*this), _right, "array",   JSONArray&)   \
    OVERLOAD_OPERATOR_CUSTOM_TYPES(_op, (*this), _right, "null",    JSONNull&)    \
    std::cout << this->getType() << std::endl;       \
    /* operator: #_op */  \
    assert(false); \
};

#define OVERLOAD_OPERATOR_CUSTOM_DEFINE(op, arg_cls) \
    JSONValue& operator op (arg_cls _right);

#define OPERATOR_METHOD_CUSTOM_DEFINE(op, cls, arg_cls) \
    JSONValue& operator op ( arg_cls other);

#define OPERATOR_METHOD_CUSTOM_IMPL(op, cls, arg_cls) \
    JSONValue& cls :: operator op ( arg_cls other )

#define OPERATOR_METHOD_CUSTOM_ERROR(op, cls, arg_cls ) \
JSONValue& cls :: operator op ( arg_cls other ) { \
    throw  JSONException("Invalid operations '" + std::string(#op) + "' for type: " + #arg_cls ); \
}

// ---------------------------------------

#endif //JSON_UTILS_H
