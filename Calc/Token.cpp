#include "Token.h"

bool is_digit(char ch) {
    return ((ch - '0' >= 0 && ch - '0' <= 9) ? 1 : 0);
}

bool is_alpha(char ch) {
    return ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'));
}

vector<Token> get_tokens(string str) {
    vector<Token> tokens;

    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == ' ' || str[i] == '\n') continue;

        switch (str[i]) {
        case '(':
            tokens.push_back(Token{ TokenType::LP });
            break;
        case ')':
            tokens.push_back(Token{ TokenType::RP });
            break;
        case '+':
            if (str[i + 1] == '+') {
                if (str[i + 2] == '+') {
                    throw exception("Error: Bad operator(+++...)");
                }
                tokens.push_back(Token{ TokenType::Inc });
                ++i;
                break;
            }
            
            tokens.push_back(Token{ TokenType::Plus });
            break;
        case '-':
            if ((i + 1) < str.size() && str[i + 1] == '-') {
                if (str[i + 2] == '-') {
                    throw exception("Error: Bad operator(---...)");
                }
                tokens.push_back(Token{ TokenType::Dec });
                ++i;
                break;
            }
            if (!tokens.empty()) {
                tokens.push_back(Token{ TokenType::Plus });
            }

            tokens.push_back(Token{ TokenType::Value, "0"});
            tokens.push_back(Token{ TokenType::Minus });
            break;
        case '*':
            tokens.push_back(Token{ TokenType::Mul });
            break;
        case '/':
            tokens.push_back(Token{ TokenType::Div });
            break;
        default:
            bool points = false;
            string value = "";
            while (is_digit(str[i]) || str[i] == '.') {
                if (str[i] == '.' && points) {
                    throw exception("Error: Bad syntax!");
                }
                else if (str[i] == '.') {
                    points = true;
                    value += str[i];
                }
                else {
                    value += str[i];
                }
                ++i;
            }
            if ((str[i] != 32 && str[i] < 40 && str[i] != 0) ||
                str[i] > 47) {
                throw exception("Error: Bad input!");
            }
            if (str[i] == 44) {
                throw exception("Error: Use '.' instead of ','!");
            }
            tokens.push_back(Token{ TokenType::Value, value });
            --i;
        }
    }
    return tokens;
}