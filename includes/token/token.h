#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <iostream>
#include "../shunting_yard/constants_shunting_yard.h"

using namespace std;

class Token
{
protected:
    string _TokenString;
    TOKEN_TYPES _type;
public:
    Token();
    Token(std::string& input,TOKEN_TYPES typeInput);
    virtual ~Token(){};
    friend ostream& operator <<(ostream& outs, const Token& Token);
    virtual void print(ostream& out) const;
    virtual double Num();       //return double (integer type)
    virtual string op();        //return operator string 
                                //(function and operator types)

    virtual int prec();         //return precedence integer (all types)
    TOKEN_TYPES type();         //return TOKEN_TYPE (all types)
};
#endif