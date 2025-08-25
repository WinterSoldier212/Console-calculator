#include "stdafx.h"
#include "Token.h"
#include "Expression.h"

optional<long double> calc(string& expr) {
    optional<long double> res{};
    try {
        vector<Token> tokens = get_tokens(expr);
        res = calc_expr(tokens);
    }
    catch (exception ex) {
        cout << ex.what() << endl;
    }
    return res;
}

void help() {
    cout << "---------------------------------" << endl;
    cout << "The following statements are listed in\ndecreasing order of their execution priority:" << endl << endl;
    cout << "Binary Operator + and -" << endl;
    cout << "\t100 + 50 -> 150" << endl;
    cout << "\t100 - 50 -> 50" << endl;
    cout << "Unary Operator -" << endl;
    cout << "\t-(100 / 2) -> -50" << endl;
    cout << "Binary Operator * and /" << endl;
    cout << "\t10 * 15 -> 150" << endl;
    cout << "\t100 / 30 -> 3.333" << endl;
    cout << "Unary Operator ++" << endl;
    cout << "\t++(++8)) -> 10" << endl;
    cout << "Unary Operator --" << endl;
    cout << "\t--(--12) -> 10" << endl;

    cout << endl;

    cout << "Use ( and ) to increase operator priority." << endl;
    cout << "---------------------------------" << endl;
    cout << "Try to find Easter eggs! To do this,\nyou need to enter a number or a specific expression" << endl;
    cout << "---------------------------------" << endl;
}

void cls() {
    system("CLS");
    cout << setprecision(3) << fixed 
        << "---------------------------------" << endl
        << "Enter -h or help for show options" << endl
        << "Enter -c or cls for clear console" << endl
        << "---------------------------------" << endl;
}

void seven_seven_seven() {
    cout << "You have found one of the Easter eggs!" << endl << endl;

    cout << "You got lucky) and fell out: " << 0 + rand() % 101 << endl;
    cout << "And actually, it's not a casino!\nGet out of here, asshole!" << endl;
}

int main() {
    srand(time(NULL));

    cout << setprecision(3) << fixed
        << "---------------------------------" << endl
        << "Enter -h or help for show options" << endl
        << "Enter -c or cls for clear console" << endl
        << "---------------------------------" << endl;

    string expr;
    while (1) {
        do {
            cout << ">>> ";
            getline(cin, expr);
        } while (expr.size() == 0);

        if (expr == "777") {
            seven_seven_seven();
            continue;
        }
        if (expr == "cls" || expr == "-c") {
            cls();
            continue;
        }
        else if (expr == "help" || expr == "-h") {
            help();
            continue;
        }

        optional<long double> result = calc(expr);
        if (result.has_value()) {
            cout << "$ " << result.value() << endl;
        }
    }
    return 0;
}