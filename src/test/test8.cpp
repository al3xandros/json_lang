#include "../lib/JSONlang.h"
JSON(string)=STRING("welcome csd")
JSON(number) = NUMBER(5059)
JSON(number2) = NUMBER(5158)
JSON(Truth) = TRUE 
JSON(Lie)= FALSE
JSON(nullreference) = NULL
JSON(object)=OBJECT{}
JSON(array) =ARRAY

PROGRAM_BEGIN
PRINT STRING("ALL SIMPLE PRINTS HERE")
PRINT string
PRINT number
PRINT number2
PRINT Truth
PRINT Lie
PRINT nullreference
PRINT object
PRINT array



PRINT STRING ("SIZE OF FUNCTIONALITY HERE ")
PRINT SIZE_OF(string)
PRINT SIZE_OF(number)
PRINT SIZE_OF(number2)
PRINT SIZE_OF(Truth)
PRINT SIZE_OF(Lie)
PRINT SIZE_OF(nullreference)
PRINT SIZE_OF(object)
PRINT SIZE_OF(array)



PRINT STRING ("IS EMPTY HERE ")
PRINT IS_EMPTY(string)
PRINT IS_EMPTY(number)
PRINT IS_EMPTY(number2)
PRINT IS_EMPTY(Truth)
PRINT IS_EMPTY(Lie)
PRINT IS_EMPTY(nullreference)
PRINT IS_EMPTY(object)
PRINT IS_EMPTY(array)
PRINT STRING ("HAS KEY HERE ")
PRINT HAS_KEY(string,"hello")
PRINT HAS_KEY(number,"hello")
PRINT HAS_KEY(Truth,"hello")
PRINT HAS_KEY(Lie,"hello")
PRINT HAS_KEY(nullreference,"hello")
PRINT HAS_KEY(object,"hello")
PRINT HAS_KEY(array,"hello")




PRINT STRING ("TYPE OF HERE ")
PRINT TYPE_OF(string)
PRINT TYPE_OF(number)
PRINT TYPE_OF(number2)
PRINT TYPE_OF(Truth)
PRINT TYPE_OF(Lie)
PRINT TYPE_OF(nullreference)
PRINT TYPE_OF(object)
PRINT TYPE_OF(array)

PRINT STRING ("+ = -  * / % <= >= for NUMBER HERE")
JSON(test1)=number + number2 
PRINT test1
JSON(test2)= number - number2
PRINT test2
PRINT test1 * test2 * number * number2 / number2 % (number2 + NUMBER(4) * NUMBER(2) + NUMBER(1))
JSON(test3)= test1 <= test2
PRINT test3
PRINT test1 * test2 / NUMBER(3)
PRINT test2 * (NUMBER(0) / NUMBER(1)) % NUMBER(2) % NUMBER(4) + NUMBER(5)
/*PRINT NUMBER(0)/NUMBER(0) */  /*Works please let it in the comments cause of the exception */
PRINT STRING ("+  for STRING HERE")

JSON(test4)=STRING("hello") + STRING(" world") +( STRING (" I LOVE") + STRING("CSD FOR EVER")+ STRING("(NOPE)"))
PRINT test4 + STRING(" WAKANDA FOR EVER")

PRINT STRING ("+ for ARRAY HERE HERE")
JSON(array2) =ARRAY[STRING ("HELLO"), test1,test3,test2]
JSON(array3)= array + array2 /*Can't use the same array for + operator (for example array=array+ array2)!! / cant assign ro same value, known problem */
JSON(array4)=ARRAY + ARRAY + ARRAY
PRINT array3
PRINT array4
PRINT SIZE_OF(array3)
PRINT SIZE_OF(array4)

PRINT STRING ("+ for OBJECT HERE HERE")

JSON(object2) = OBJECT{KEY(NAME) : STRING("EMIRALDO"), KEY(AGE) : NUMBER(21)}
JSON(object3) = OBJECT{KEY(NAME) : STRING("ALEX"), KEY(AGE) : NUMBER(21)}
JSON(object4) = object + object2 + object3
PRINT STRING("---------------"), object4 /*Doesnt add the object3 key value and keeps the first one which is object2 at + operator */
PRINT OBJECT{} + OBJECT{} + OBJECT{} + OBJECT{} + OBJECT{} + OBJECT{}
PRINT OBJECT{} + object4 + OBJECT{KEY(NAME) : STRING("TEST")}

PRINT STRING ("LOGICAL OPERATIONS FOR BOOLEANS ")
PRINT !!FALSE
PRINT !!TRUE
JSON(val)= !Lie && Truth && (FALSE || TRUE) && !(!TRUE || FALSE) && (FALSE || Truth) 
PRINT val


PRINT STRING ("EQUALITY OPERATIONS")

PRINT NUMBER(3) == NUMBER(1)
PRINT STRING("GEIA") == STRING("GEIA")
PRINT ARRAY[NUMBER(3),NUMBER(4)] == ARRAY[NUMBER(4),NUMBER(3)]
PRINT ARRAY[NUMBER(3),NUMBER(4)] != ARRAY[NUMBER(3), NUMBER(4)]
PRINT OBJECT{} == OBJECT{}
PRINT OBJECT{KEY(name) : STRING("EMI"), KEY("age") : NUMBER(12)} == OBJECT{KEY(name) : STRING("EMI"), KEY(age) : NUMBER(12)} /*the age isnot 'age' ??? */
PRINT OBJECT{KEY(age) : NUMBER(12), KEY(name) : STRING("ALEX")} == OBJECT{KEY(name) : STRING("ALEX"), KEY(age) : NUMBER(12)}
PRINT OBJECT{KEY(age) : NUMBER(12), KEY(name) : STRING("ALEX")} == OBJECT{KEY(name) : STRING("ALEX")}  + OBJECT{KEY(age) : NUMBER(12)}
/* next is: ERROR jsonexeception, expected because the key age has different types, this is according to the definition */
/* PRINT OBJECT{KEY(age) : NUMBER(12), KEY(name) : STRING("ALEX")} == (OBJECT{KEY(name) : STRING("ALEX")}  + OBJECT{KEY(age) : STRING("12")}) */
PRINT NULL == NULL
PRINT NUMBER(6) == NUMBER(1) * NUMBER(6)
PRINT STRING("BEAUTIFUL DAY TO DIE")== STRING("BEAUTIFUL") + STRING(" DAY") + STRING (" TO") + STRING(" DIE")
PRINT ARRAY[NUMBER(1)] == ARRAY[NUMBER(10)- NUMBER(9)]
JSON(OBJECTT1)=OBJECT{KEY(name) : STRING("GIANNIS")}
JSON(OBJECTT2)=OBJECT{KEY(jesus) : STRING("GIANNIS")}
PRINT HAS_KEY(OBJECTT1, "name") == HAS_KEY(OBJECTT2, "jesus")
PRINT SIZE_OF(OBJECTT1) == SIZE_OF(OBJECTT2) /*prints one newline for some reason*/
PRINT TYPE_OF(OBJECTT1) == TYPE_OF(OBJECTT2)

PRINT STRING("ASSIGN OPERATORS")
PRINT array // []
SET array[0] ASSIGN NUMBER(3) - NUMBER(14)
PRINT array // [-11]
SET array[50] ASSIGN NUMBER(40) - NUMBER(14)
PRINT array // [null .. 50 values .., "Jokes on you now you are string"]
SET array[50] ASSIGN STRING("Jokes on you now you are string")  
PRINT array
SET array[10] ASSIGN OBJECT{KEY(test) : STRING("HEHEHE")}
PRINT array
SET array[10]["test"] ASSIGN OBJECT{KEY(test2) : STRING("MOUAHAHA")}
PRINT array
SET array[10]["test"]["test2"] ASSIGN OBJECT{KEY(test3) : STRING("WOW")}
PRINT array
SET array[10]["test"]["test2"]["test3"] ASSIGN OBJECT{KEY(test4) : OBJECT{KEY(test5) : STRING("FINITO")}}
PRINT array
PRINT array[10]
SET array[10] ASSIGN ARRAY[STRING("AND NOW BACK TO STRING")]
SET array[10][2] ASSIGN STRING("MOUAHAHA ")
SET array[10][1] ASSIGN NULL
PRINT array
SET array[10] ASSIGN NULL
PRINT array
SET object["name"] ASSIGN OBJECT {KEY(a) : STRING("alpha")}
PRINT object
PRINT object["name"]
SET object["name"] ASSIGN STRING("beta") /*this work fine but the below has error*/
PRINT object["name"]
PRINT object2
PRINT object2
SET object2["NAME"] ASSIGN TRUE // jsonexception error, probably and error with the parent node not being copied correctly
 /* or the child node is moved to another node without updating it */
PRINT object2["NAME"] /**it has value emiraldo but doesnt work xd */
SET object2["test4"] ASSIGN ARRAY[STRING("MIXALIS"),NUMBER(33)]
PRINT object2
SET object2["test4"][10] ASSIGN TRUE
PRINT object2
// ok up to here
/*Look fine except the end*/
PRINT STRING("APPEND HERE")

PRINT array

SET array APPEND NUMBER(33), ARRAY[
    NUMBER(14), SIZE_OF(object2), HAS_KEY(object2,"test4"), NULL, OBJECT{
        KEY(OW):STRING("NICE")
    }
], !TRUE, OBJECT {
    KEY(name) : NULL
} == OBJECT {
    KEY(name) : NULL
}, NUMBER(-10) != NUMBER(10), array[50] + STRING(" ?????STILL LAUGHING") /*ADD THE NEW STRING AND MODIEFIES THE ARRAY[50]????????????/*/

PRINT array

PRINT STRING("ERASE AND FINITO ")

PRINT array
ERASE array[0]
/* ERASE array[100] // invalid index, now throws JSONException, as should be */
PRINT array
PRINT object2
/* ERASE object2["name"]  // invalid key, now throws JSONException, as should be */
PRINT object2
PRINT array
PRINT STRING("------ CUSTOM CASE -----")
JSON(asd) = ARRAY[NUMBER(123)]
PRINT asd
ERASE asd[0]
PRINT asd[0] // printd null, expected behaviour, probably not correct though
PRINT asd
PRINT STRING("------ CUSTOM CASE -----")
PRINT array[51][1]
ERASE array[51][1] // JSONEXC, expected, item 52 is boolean, although the error message is misleading  */
PRINT STRING("-----------")
PRINT array
ERASE array[51][3]["OW"] // JSONEXC, expected, item 52 is boolean, although the error message is misleading  */
PRINT array
ERASE array[51] // JSONEXC, expected, item 54 is boolean, although the error message is misleading  */
/* ERASE nullreference // JSONEXC, expected, nullreference */
PRINT array
/*ERASE array[0][0] Get JSONEXCEP AS expected */
JSON (Alex) = OBJECT{KEY(name) : STRING("wow") , KEY(alekos) : STRING("3"),KEY(arr) : ARRAY[NUMBER(3),NUMBER(4),
    OBJECT{
        KEY(NAME) : NUMBER(30),
        KEY(AGE) : NUMBER(40)
    } + OBJECT{
        KEY(AGE) : NUMBER(40)
}]}
PRINT Alex
ERASE Alex["name"]
PRINT Alex
ERASE Alex["arr"][2]["NAME"]
PRINT Alex
ERASE Alex["arr"][2]["AGE"]
PRINT Alex


PROGRAM_END
