#include "JSONArray.h"
#include "JSONBoolean.h"
#include "json_utils.h"
#include "JSONNull.h"
#include "JSONObject.h"
#include <cassert>

int JSONArray::size() const { return this->values.size(); }

bool JSONArray::isEmpty() const { return this->values.empty(); }

bool JSONArray::hasKey(std::string key) const {
    return false;
}

std::string JSONArray::getType() const { return "array"; }

std::string JSONArray::repr() const {
    std::string tmp = "[";
    for (auto& v : values) {
        tmp += v->repr() + ", ";
    }
    if (tmp != "[") {
        tmp = tmp.substr(0, tmp.size() - 2);
    }
    tmp += "]";
    return tmp;
}


OPERATOR_METHOD_SUBC_IMPL(+, JSONArray) {
    JSONValue& t1 = this->clone();
    assert(t1.getType() == "array");
    JSONArray& t1p = dynamic_cast<JSONArray&>(t1);

    JSONValue& t2 = (&other)->clone();
    assert(t2.getType() == "array");
    JSONArray& t2p = dynamic_cast<JSONArray&>(t2);


    t1p.values.insert(t1p.values.end(), t2p.values.begin(), t2p.values.end());
    for (auto* v : t1p.values) {
        v->parent = &t1p;
    }
    return t1p;
}

OPERATOR_METHOD_SUBC_ERROR(-, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(*, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(/, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(%, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(>=, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(>, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(<=, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(<, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(&&, JSONArray)
OPERATOR_METHOD_SUBC_ERROR(||, JSONArray)

OPERATOR_METHOD_SUBC_IMPL(==, JSONArray) {
    if (this->size() != other.size()) {
        return (*(new JSONBoolean(false)));
    }
    JSONBoolean& _true = *(new JSONBoolean(true));
    for (int i = 0; i < (int)this->values.size(); i++) {

        auto* this_inner = this->values[i];
        auto* other_inner = other.values[i];

        auto& ret = ((*this_inner) == (*other_inner));
        assert(ret.getType() == "boolean");
        auto& tmp = dynamic_cast<JSONBoolean&>(ret);

        if (!tmp.to_bool()) {
            return !_true;
        }
    }
    return _true;
}
OPERATOR_METHOD_SUBC_IMPL(!=, JSONArray) {
    auto& tmp1 = (this->operator==(other));
    assert(tmp1.getType() == "boolean");
    return !tmp1;
}

JSONValue& JSONArray::operator!() {
    throw JSONException("Invalid operations '" + std::string("||") +
                        "' for type: " + this->getType());
}


OPERATOR_METHOD_CUSTOM_IMPL([], JSONArray, JSONValue&) {
    (&other)->parent = this;
    values.push_back(&other);
    return *this;
}

OPERATOR_METHOD_CUSTOM_IMPL([], JSONArray, std::vector<JSONValue*>&) {
    this->values.insert(this->values.end(), other.begin(), other.end());
    for (auto* v : this->values) {
        v->parent = this;
    }
    return *this;
}

OPERATOR_METHOD_CUSTOM_IMPL([], JSONArray, int) {
    assert(other >= 0);
    this->last_accessed = other;
    if ((unsigned long)other >= this->values.size()) {
        auto* t = new JSONNull();
        t->parent = this;
        return (*t);
    }
    return *(this->values[other]);
}

OPERATOR_METHOD_CUSTOM_ERROR([], JSONArray, std::string )


OPERATOR_METHOD_CUSTOM_IMPL(|=, JSONArray, JSONValue&) {
    int tmp_last_accessed = this->getLastAccessed();
    if(tmp_last_accessed < 0) {
        throw JSONException("trying to assign a root JSON variable | unimplemented");
    }

    if (tmp_last_accessed >= (int)this->values.size()) {
        int k = tmp_last_accessed - this->values.size() + 1;
        for (int i = k; i > 0; --i) {
            auto* t = new JSONNull();
            t->parent = this;
            this->values.push_back(t);
        }
    }
    if (this->values[tmp_last_accessed]->getType() == "array" || this->values[tmp_last_accessed]->getType() == "object") {
        try {
            this->values[tmp_last_accessed]->operator|=(other);
            return this->getParent();
        } catch (JSONException& e) {}
    }


    this->values;
    this->values[tmp_last_accessed] = &other;
    this->values[tmp_last_accessed]->parent = this;
    tmp_last_accessed = -1;

    return this->getParent();
}


OPERATOR_METHOD_CUSTOM_IMPL(+=, JSONArray, JSONValue&) {
    this->operator[](other);
    return *this;
}



JSONValue &JSONArray::operator~() {
    if (this->parent == nullptr) {
        this->values.clear();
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

void JSONArray::eraseLastAccessed() {
    int tmp_last_accessed = this->getLastAccessed();
    if (tmp_last_accessed >= (int)this->values.size()) {
        throw JSONException("trying to erase from array with size "
                            + std::to_string(this->size())
                            + " an item at index: " + std::to_string(tmp_last_accessed));
    }
    this->values.erase(this->values.begin() + tmp_last_accessed, this->values.begin() + tmp_last_accessed + 1);
    tmp_last_accessed = -1;
}

JSONValue &JSONArray::clone() {
    JSONArray* ret = new JSONArray();
    int i = 0;
    for (auto* v: this->values) {
        ret->values.push_back(&v->clone());
    }
    return *ret;
}
