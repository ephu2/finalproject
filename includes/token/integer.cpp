#include "integer.h"

Integer::Integer(double input){
    _TokenString = to_string(input);
    _type = INTEGER;
    _num=input;
}

Integer::Integer(string input){
    _TokenString = input;
    _type = INTEGER;
    _num=stod(input);
}

double Integer::Num(){
    return _num;
}