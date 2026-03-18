#include "JSONBoolean.h"
#include "JSONException.h"
#include "JSONValue.h"
#include "json_utils.h"

class JSONNull : public JSONValue {
  public:
    int size() const override;

    bool isEmpty() const override;
    bool hasKey(std::string key) const override;
    std::string getType() const override;
    std::string repr() const override;
    JSONValue & clone() override;

    OPERATOR_METHOD_SUBC_DEFINE(+, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(-, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(*, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(/, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(%, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(>=, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(>, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(<=, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(<, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(&&, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(||, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(==, JSONNull);
    OPERATOR_METHOD_SUBC_DEFINE(!=, JSONNull);
    JSONValue& operator!();

    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNull, JSONValue&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNull, std::vector<JSONValue*>&)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNull, int)
    OPERATOR_METHOD_CUSTOM_DEFINE([], JSONNull, std::string)

    OPERATOR_METHOD_CUSTOM_DEFINE(|=, JSONNull, JSONValue&);
    OPERATOR_METHOD_CUSTOM_DEFINE(+=, JSONNull, JSONValue&);
    JSONValue& operator~();
};
