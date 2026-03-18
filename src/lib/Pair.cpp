#include "Pair.h"

Pair* operator*=(Pair* self, JSONValue& other) {
    self->value = &other;
    return self;
}