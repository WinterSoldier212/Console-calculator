#pragma once
#include "stdafx.h"

enum TokenType {
    //(   )
    LP, RP,
    //+      -       *    /
    Plus, Minus, Mul, Div,

    Value, Inc, Dec
};

struct Token {
    TokenType type;
    optional<string> value;
};

vector<Token> get_tokens(string str);