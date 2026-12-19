#include "TPostfix.h"
#include "TStack.h"
#include <sstream>
#include <cctype>
#include <cmath>
#include <iostream>

TPostfix::TPostfix(std::string expr) {
    infix = expr;
}

std::string TPostfix::getInfix() {
    return infix;
}

std::string TPostfix::getPostfix() {
    return postfix;
}

bool TPostfix::isOperator(std::string s) {
    if (s == "+" || s == "-" || s == "*" || s == "/") return true;
    return false;
}

bool TPostfix::isFunction(std::string s) {
    if (s == "sin") return true;
    return false;
}

bool TPostfix::isNumber(std::string s) {
    if (s.empty()) return false;
    std::istringstream iss(s);
    double d;
    iss >> d;
    if (iss.fail()) return false;
    return iss.eof();
}

bool TPostfix::isVariable(std::string s) {
    if (s.empty()) return false;
    if (!isalpha((unsigned char)s[0])) return false;
    for (int i = 0; i < (int)s.size(); i++) {
        if (!isalnum((unsigned char)s[i]) && s[i] != '_') return false;
    }
    if (s == "sin" || s == "cos" || s == "ln" || s == "exp") return false;
    return true;
}

int TPostfix::priority(std::string op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    return 0;
}

void TPostfix::tokenize() {
    tokens.clear();
    int i = 0;
    int n = infix.size();

    while (i < n) {
        char c = infix[i];

        if (isspace((unsigned char)c)) {
            i++;
            continue;
        }

        if (isdigit((unsigned char)c) || c == '.') {
            int start = i;
            while (i < n && (isdigit((unsigned char)infix[i]) || infix[i] == '.')) {
                i++;
            }
            tokens.push_back(infix.substr(start, i - start));
            continue;
        }

        if (isalpha((unsigned char)c)) {
            int start = i;
            while (i < n && (isalnum((unsigned char)infix[i]) || infix[i] == '_')) {
                i++;
            }
            tokens.push_back(infix.substr(start, i - start));
            continue;
        }

        if (c == '(' || c == ')' || c == '+' || c == '-' || c == '*' || c == '/') {
            std::string t(1, c);
            tokens.push_back(t);
            i++;
            continue;
        }

        std::cout << "ќшибка: недопустимый символ '" << c
            << "' в позиции " << i << std::endl;
        tokens.clear();
        return;
    }
}

void TPostfix::toPostfix() {
    tokenize();

    if (tokens.empty()) {
        std::cout << "ќшибка: пустое выражение" << std::endl;
        return;
    }

    std::vector<std::string> output;
    TStack<std::string> ops(200);

    bool expectOperand = true;
    bool unaryMinusAllowed = true;
    bool topIsUnaryMinus = false;   // <-- Ќќ¬џ… ‘Ћј√

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string t = tokens[i];

        if (isNumber(t)) {
            if (!expectOperand) {
                std::cout << "ќшибка: лишний операнд в позиции " << i << std::endl;
                tokens.clear();
                return;
            }
            output.push_back(t);
            expectOperand = false;
            unaryMinusAllowed = false;
            
        }
        else if (isFunction(t)) {
            if (!expectOperand) {
                std::cout << "ќшибка: функци€ не на месте, позици€ " << i << std::endl;
                tokens.clear();
                return;
            }
            ops.push(t);
            if (i + 1 >= (int)tokens.size() || tokens[i + 1] != "(") {
                std::cout << "ќшибка: после функции ожидаетс€ '(' в позиции " << i << std::endl;
                tokens.clear();
                return;
            }
            unaryMinusAllowed = true;
            topIsUnaryMinus = false;
        }
        else if (isVariable(t)) {
            if (!expectOperand) {
                std::cout << "ќшибка: лишн€€ переменна€ в позиции " << i << std::endl;
                tokens.clear();
                return;
            }
            output.push_back(t);
            expectOperand = false;
            unaryMinusAllowed = false;
            
        }
        else if (t == "(") {
            ops.push(t);
            expectOperand = true;
            unaryMinusAllowed = true;
            topIsUnaryMinus = false;
        }
        else if (t == ")") {
            if (expectOperand) {
                std::cout << "ќшибка: пустые скобки в позиции " << i << std::endl;
                tokens.clear();
                return;
            }

            // если на вершине унарный минус Ч выталкиваем его первым
            if (topIsUnaryMinus) {
                output.push_back(ops.pop());
                topIsUnaryMinus = false;
            }

            while (!ops.isEmpty() && ops.top() != "(") {
                output.push_back(ops.pop());
            }

            if (ops.isEmpty()) {
                std::cout << "ќшибка: лишн€€ ')' в позиции " << i << std::endl;
                tokens.clear();
                return;
            }

            ops.pop(); // '('

            if (!ops.isEmpty() && isFunction(ops.top())) {
                output.push_back(ops.pop());
            }

            expectOperand = false;
            unaryMinusAllowed = false;
        }
        else if (t == "-" && expectOperand && unaryMinusAllowed) {
            output.push_back("0");
            ops.push("-");
            topIsUnaryMinus = true;    // <-- помечаем
            expectOperand = true;
            unaryMinusAllowed = true;
        }
        else if (isOperator(t)) {
            if (expectOperand) {
                std::cout << "ќшибка: оператор без операнда в позиции " << i << std::endl;
                tokens.clear();
                return;
            }

            // если на вершине унарный минус Ч выталкиваем его первым
            if (topIsUnaryMinus) {
                output.push_back(ops.pop());
                topIsUnaryMinus = false;
            }

            while (!ops.isEmpty() && isOperator(ops.top()) &&
                priority(ops.top()) >= priority(t)) {
                output.push_back(ops.pop());
            }

            ops.push(t);
            expectOperand = true;
            unaryMinusAllowed = true;
        }
        else {
            std::cout << "ќшибка: неизвестный токен '" << t << "' в позиции " << i << std::endl;
            tokens.clear();
            return;
        }
    }

    if (expectOperand) {
        std::cout << "ќшибка: выражение обрываетс€ оператором" << std::endl;
        tokens.clear();
        return;
    }

    // если в конце осталс€ унарный минус на вершине Ч выталкиваем
    if (topIsUnaryMinus) {
        output.push_back(ops.pop());
        topIsUnaryMinus = false;
    }

    while (!ops.isEmpty()) {
        if (ops.top() == "(") {
            std::cout << "ќшибка: не закрыта скобка" << std::endl;
            tokens.clear();
            return;
        }
        output.push_back(ops.pop());
    }

    postfix = "";
    for (int i = 0; i < (int)output.size(); i++) {
        if (i > 0) postfix += " ";
        postfix += output[i];
    }

    tokens = output;
}

double TPostfix::calculate() {
    std::map<std::string, double> vars;

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string t = tokens[i];
        if (isVariable(t)) {
            if (vars.find(t) == vars.end()) {
                std::cout << "¬ведите значение " << t << " = ";
                double v;
                std::cin >> v;
                vars[t] = v;
            }
        }
    }

    return calculate(vars);
}

double TPostfix::calculate(std::map<std::string, double> vars) {
    if (tokens.empty()) {
        std::cout << "ќшибка: выражение не переведено в ќѕ«" << std::endl;
        return 0;
    }

    TStack<double> st(200);

    for (int i = 0; i < (int)tokens.size(); i++) {
        std::string t = tokens[i];

        if (isNumber(t)) {
            double d;
            std::istringstream iss(t);
            iss >> d;
            st.push(d);
        }
        else if (isFunction(t)) {
            if (st.isEmpty()) {
                std::cout << "ќшибка: нет аргумента дл€ " << t << std::endl;
                return 0;
            }
            double a = st.pop();
            st.push(sin(a));
        }
        else if (isVariable(t)) {
            if (vars.find(t) == vars.end()) {
                std::cout << "ќшибка: нет значени€ дл€ " << t << std::endl;
                return 0;
            }
            st.push(vars[t]);
        }
        else if (isOperator(t)) {
            if (st.size() < 2) {
                std::cout << "ќшибка: недостаточно операндов дл€ " << t << std::endl;
                return 0;
            }
            double b = st.pop();
            double a = st.pop();

            if (t == "+") st.push(a + b);
            else if (t == "-") st.push(a - b);
            else if (t == "*") st.push(a * b);
            else if (t == "/") {
                if (b == 0) {
                    std::cout << "ќшибка: деление на ноль" << std::endl;
                    return 0;
                }
                st.push(a / b);
            }
        }
        else {
            std::cout << "ќшибка: неизвестный токен " << t << std::endl;
            return 0;
        }
    }

    if (st.size() != 1) {
        std::cout << "ќшибка: некорректное выражение" << std::endl;
        return 0;
    }

    return st.pop();
}