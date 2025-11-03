#include <iostream>
#include <stack>
#include <string>
using namespace std;

class ExpressionConverter {
private:
    int precedence(char op) {
        if (op == '^') return 3;
        if (op == '*' || op == '/') return 2;
        if (op == '+' || op == '-') return 1;
        return 0;
    }
    bool isOperator(char c) {
        return (c == '+' || c == '-' || c == '*' || c == '/' || c == '^');
    }

    bool isOperand(char c) {
        return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
    }

    string reverseString(string str) {
        string reversed = "";
        for (int i = str.length() - 1; i >= 0; i--) {
            reversed += str[i];
        }
        return reversed;
    }

public:
    string infixToPostfix(string infix) {
        stack<char> s;
        string postfix = "";

        for (int i = 0; i < infix.length(); i++) {
            char c = infix[i];

            if (isOperand(c)) {
                postfix += c;
            }
            else if (c == '(') {
                s.push(c);
            }
            else if (c == ')') {
                while (!s.empty() && s.top() != '(') {
                    postfix += s.top();
                    s.pop();
                }
                if (!s.empty()) s.pop();
            }
            else if (isOperator(c)) {
                while (!s.empty() && precedence(s.top()) >= precedence(c) && s.top() != '(') {
                    postfix += s.top();
                    s.pop();
                }
                s.push(c);
            }
        }

        while (!s.empty()) {
            postfix += s.top();
            s.pop();
        }

        return postfix;
    }

    string infixToPrefix(string infix) {
        infix = reverseString(infix);

        for (int i = 0; i < infix.length(); i++) {
            if (infix[i] == '(') {
                infix[i] = ')';
            }
            else if (infix[i] == ')') {
                infix[i] = '(';
            }
        }

        stack<char> s;
        string prefix = "";

        for (int i = 0; i < infix.length(); i++) {
            char c = infix[i];

            if (isOperand(c)) {
                prefix += c;
            }
            else if (c == '(') {
                s.push(c);
            }
            else if (c == ')') {
                while (!s.empty() && s.top() != '(') {
                    prefix += s.top();
                    s.pop();
                }
                if (!s.empty()) s.pop();
            }
            else if (isOperator(c)) {
                while (!s.empty() && precedence(s.top()) > precedence(c) && s.top() != '(') {
                    prefix += s.top();
                    s.pop();
                }
                s.push(c);
            }
        }

        while (!s.empty()) {
            prefix += s.top();
            s.pop();
        }

        prefix = reverseString(prefix);
        return prefix;
    }

    void displayConversion(string infix) {
        cout << "Infix Expression: " << infix << endl;
        cout << "Postfix Expression: " << infixToPostfix(infix) << endl;
        cout << "Prefix Expression: " << infixToPrefix(infix) << endl;
        cout << endl;
    }
};

int main() {
    ExpressionConverter converter;

    converter.displayConversion("A+B*C");
    converter.displayConversion("(A+B)*C");
    converter.displayConversion("A+B*C-D/E");
    converter.displayConversion("(A+B)*(C-D)");
    converter.displayConversion("A^B^C");
    converter.displayConversion("((A+B)*C-D)/E");
    converter.displayConversion("A+B*(C^D-E)");

    string customInfix;
    cout << "Enter custom infix expression: ";
    cin >> customInfix;
    converter.displayConversion(customInfix);

    return 0;
}
