#include "JSONObject.h"
#include "JSONBoolean.h"
#include "JSONException.h"
#include "json_utils.h"
#include "JSONNull.h"
#include "JSONArray.h"
#include <cassert>

int JSONObject::size() const { return hashmap.size(); }
bool JSONObject::isEmpty() const { return hashmap.empty(); };

bool JSONObject::hasKey(std::string key) const {
    auto it = hashmap.find(key);
    if (it != hashmap.end()) {
        return true;
    }
    return false;
};

std::string JSONObject::getType() const { return "object"; }

std::string JSONObject::repr() const {
    std::string tmp = "{";
    for (auto v : hashmap) {
        tmp += "\"" + v.first + "\":";
        tmp += v.second->repr() + ", ";
    }
    if (tmp != "{") {
        tmp = tmp.substr(0, tmp.size() - 2);
    }
    tmp += "}";
    return tmp;
};

OPERATOR_METHOD_SUBC_IMPL(+, JSONObject) {
    JSONValue& t1 = this->clone();
    assert(t1.getType() == "object");
    JSONObject& t1p = dynamic_cast<JSONObject&>(t1);

    JSONValue& t2 = (&other)->clone();
    assert(t2.getType() == "object");
    JSONObject& t2p = dynamic_cast<JSONObject&>(t2);


    t1p.hashmap.insert(t2p.hashmap.begin(), t2p.hashmap.end());
    for (auto v : t1p.hashmap) {
        v.second->parent = &t1p;
    }
    return t1p;
}

OPERATOR_METHOD_SUBC_ERROR(-, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(*, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(/, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(%, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(>=, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(>, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(<=, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(<, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(&&, JSONObject)
OPERATOR_METHOD_SUBC_ERROR(||, JSONObject)

OPERATOR_METHOD_SUBC_IMPL(==, JSONObject) {
    auto& _false = *(new JSONBoolean(false));
    if (this->size() != other.size())
        return _false;

    for (auto v: this->hashmap) {
        if (!other.hasKey(v.first)) {
            return _false;
        }
        auto& ret = *v.second == *other.hashmap[v.first];
        assert(ret.getType() == "boolean");
        JSONBoolean& tmp = dynamic_cast<JSONBoolean&>(ret);
        if (!tmp.to_bool())
            return _false;
    }

    for (auto v: other.hashmap) {
        if (!this->hasKey(v.first)) {
            return _false;
        }
        auto& ret = *v.second == *this->hashmap[v.first];
        assert(ret.getType() == "boolean");
        JSONBoolean& tmp = dynamic_cast<JSONBoolean&>(ret);
        if (!tmp.to_bool())
            return _false;
    }

    return !_false;
}
OPERATOR_METHOD_SUBC_IMPL(!=, JSONObject) {
    auto& v = this->operator==(other);
    assert(v.getType() == "boolean");
    return !(dynamic_cast<JSONBoolean&>(v));
}

JSONValue& JSONObject::operator!() {
    throw JSONException("Invalid operations '" + std::string("!") +
                        "' for type: " + this->getType());
}

OPERATOR_METHOD_CUSTOM_ERROR([], JSONObject, JSONValue&);
OPERATOR_METHOD_CUSTOM_ERROR([], JSONObject, std::vector<JSONValue*>&);
OPERATOR_METHOD_CUSTOM_ERROR([], JSONObject, int);

OPERATOR_METHOD_CUSTOM_IMPL([], JSONObject, std::string ) {
    if (other.empty()) {
        throw JSONException("kant have zero-length key");
    }
    last_accessed = other;
    if (!this->hasKey(other)) {
        auto* t = new JSONNull();
        t->parent = this;
        return *t;
    }
    return *(this->hashmap[other]);
}

OPERATOR_METHOD_CUSTOM_IMPL(|=, JSONObject, JSONValue&) {
    std::string tmp_last_accessed = this->getLastAccessed();
    if(tmp_last_accessed.empty()) {
        throw JSONException("trying to assign a root JSON variable | unimplemented");
    }

    if (this->hasKey(tmp_last_accessed) && (
            this->hashmap[tmp_last_accessed]->getType() == "array" ||
            this->hashmap[tmp_last_accessed]->getType() == "object")) {
        try {
            this->hashmap[tmp_last_accessed]->operator|=(other);
            return this->getParent();
        } catch (JSONException& e) {}
    }
    (&other)->parent = this;
    this->hashmap[tmp_last_accessed] = &other;

    return this->getParent();
}

OPERATOR_METHOD_CUSTOM_ERROR(+=, JSONObject, JSONValue&)

JSONValue &JSONObject::operator~() {
    if (this->parent == nullptr) {
        this->hashmap.clear();
        return *this;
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

void JSONObject::eraseLastAccessed() {
    std::string  tmp_last_accessed = this->getLastAccessed();
    assert(tmp_last_accessed.empty() == false);
    if( !this->hasKey(tmp_last_accessed) ) {
        throw JSONException("key not found: " + tmp_last_accessed);
    }
    this->hashmap.erase(tmp_last_accessed);
}

JSONValue &JSONObject::clone() {
    JSONObject* ret = new JSONObject();
    int i = 0;
    for (auto v: this->hashmap) {
        ret->hashmap[v.first] = &(v.second)->clone();
    }
    return *ret;
}
