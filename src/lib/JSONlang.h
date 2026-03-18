#ifndef JSONLANG_H
#define JSONLANG_H

#include "JSONArray.h"
#include "JSONBoolean.h"
#include "JSONNull.h"
#include "JSONNumber.h"
#include "JSONObject.h"
#include "JSONString.h"
#include "Aggregator.h"

#include <iostream>

// ---------- variable definitions ----------
#define TRUE (*((JSONValue*)new JSONBoolean(true)))

#define FALSE (*((JSONValue*)new JSONBoolean(false)))
#undef NULL
#define NULL (*((JSONValue*)new JSONNull()))

#define JSON(varname) ; JSONValue& varname /* start with `;` */

#define STRING(string) (*((JSONValue*)new JSONString(string)))

#define NUMBER(number) (*((JSONValue*)new JSONNumber(number)))

#define OBJECT *(JSONValue*)new JSONObject
#define KEY(keyname) (new Pair(#keyname)) *= (false) ? (FALSE)

#define ARRAY (*(new JSONArray()))

// ---------- variable manipulations ----------

#define SET ;
#define ASSIGN .getParent() |=
#define APPEND +=  Aggregator() ,
#define ERASE ; /* start with `;` */ ~

// ---------- functions ----------

#define SIZE_OF(v) NUMBER((v).size())
#define IS_EMPTY(v) (*((JSONValue*)new JSONBoolean((v).isEmpty())))
#define HAS_KEY(v, key) (*((JSONValue*)new JSONBoolean((v).hasKey(key))))
#define TYPE_OF(v) STRING((v).getType())

#define PRINT                                                                  \
    ;                                                                          \
    std::cout << std::endl; std::cout , /* start with `;` */

// ---------- directives ----------

#define PROGRAM_BEGIN                                                          \
    ;                                                                          \
    int main(int argc, char* argv[]) { /* start with `;` */
#define PROGRAM_END                                                            \
    ;std::cout << std::endl;                                                                          \
    return 0; /* start with `;` */                                             \
    }

#endif /* JSONLANG_H */
