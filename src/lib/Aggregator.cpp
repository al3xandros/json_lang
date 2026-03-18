#include "Aggregator.h"

Aggregator& operator,(Aggregator& a, JSONValue& v) {
    assert(a.array != nullptr);
    a.values.push_back(&v);
    return a;
};

Aggregator& operator+=(JSONValue& v, Aggregator&& a) {
    if (v.getType() != "array"){
        throw JSONException("invalid append for type: " + v.getType());
    }
    a.array = &(dynamic_cast<JSONArray&>(v));
    return a;
}

Aggregator::~Aggregator() {
    for (auto v : this->values) {
        this->array->operator[](*v);
    }
};