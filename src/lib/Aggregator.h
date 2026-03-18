#ifndef AGGREGATOR_H
#define AGGREGATOR_H

#include "JSONValue.h"
#include "JSONArray.h"
#include "JSONException.h"
#include <cassert>
#include <iostream>
#include <vector>

class Aggregator {
public:
    Aggregator() = default;
    ~Aggregator();
    std::vector<JSONValue*> values;
    JSONArray* array = nullptr;

    friend Aggregator& operator,(Aggregator& a, JSONValue& v);
    friend Aggregator& operator+=(JSONValue& v, Aggregator&& a);
};


#endif // AGGREGATOR_H
