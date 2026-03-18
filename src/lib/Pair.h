#include "JSONValue.h"
#include "json_utils.h"
#include <string>
#include <unordered_map>

class Pair {

  public:
    std::string key;
    JSONValue* value;
    Pair(std::string _key) : key(_key) {};
    friend Pair* operator*=(Pair* self, JSONValue& other);
};
