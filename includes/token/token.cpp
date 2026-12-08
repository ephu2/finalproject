#include "token.h"

Token::Token()
{
    _TokenString = "-1";
    _type = INTEGER;
}

Token::Token(string& input,TOKEN_TYPES typeInput)
{
    _TokenString = input;
    _type = typeInput;
}

void Token::print(ostream& outs) const{
    outs << _TokenString;
}

ostream& operator << (ostream& outs, const Token& Token){
    Token.print(outs);
    return outs;
}

TOKEN_TYPES Token::type(){
    return _type;
}
double Token::Num(){
    return -1;
}

string Token::op(){
    return "-";
}

int Token::prec(){
    return -1;
}