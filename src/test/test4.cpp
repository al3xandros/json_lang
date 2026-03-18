#include "../lib/JSONlang.h"

// define book json with an object containing data for a book
JSON(book) = ARRAY[NUMBER(123), NUMBER(321), ARRAY[NUMBER(0), NUMBER(0)]]
JSON(obj) = OBJECT {
    KEY(123) : NUMBER(123),
    KEY(123) : SIZE_OF(book),
    KEY(asd) : STRING("hello") + STRING(", world!"),
    KEY(qwe) : NUMBER(123) * NUMBER(321)
}

JSON(obj1) = OBJECT {
    KEY(inner1) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner2) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner3) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner4) : OBJECT {
        KEY(val) : NUMBER(123)
    },
}
JSON(obj2) = OBJECT {
    KEY(inner1) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner2) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner3) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner4) : OBJECT {
        KEY(val) : NUMBER(321)
    },
}

JSON(obj3) = OBJECT {
    KEY(inner2) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner3) : OBJECT {
        KEY(val) : NUMBER(123)
    },
    KEY(inner4) : OBJECT {
        KEY(val) : NUMBER(321)
    },
    KEY(inner1) : OBJECT {
        KEY(val) : NUMBER(123)
    },
}

JSON(obj4) = OBJECT{}

PROGRAM_BEGIN
PRINT obj2 == obj1, obj == obj2, obj2 == obj3, obj4
PRINT obj, obj["qwe"]
SET obj["qwe"] ASSIGN NUMBER(123)
PRINT obj, obj["qwe"]
PROGRAM_END