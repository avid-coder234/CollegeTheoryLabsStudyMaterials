#include <iostream>
#include <map>
#include <sstream>
#include <stack>
#include <cctype>
#include<algorithm>

using namespace std;


struct Symbol {
    string expression;
    double value;
};


map<string, Symbol> symbolTable;


double evaluateExpression(const string& expr) {
    stack<double> values;
    stack<char> ops;
    istringstream iss(expr);
    char token;
    
    while (iss >> token) {
        if (isdigit(token)) {
            iss.putback(token);
            double num;
            iss >> num;
            values.push(num);
        }
        else if (token == '+' || token == '-' || token == '*' || token == '/') {
            while (!ops.empty() && (
                (token == '+' || token == '-') || 
                (token == '*' || token == '/') && (ops.top() == '*' || ops.top() == '/')
            )) {
                double b = values.top(); values.pop();
                double a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                
                switch(op) {
                    case '+': values.push(a + b); break;
                    case '-': values.push(a - b); break;
                    case '*': values.push(a * b); break;
                    case '/': values.push(a / b); break;
                }
            }
            ops.push(token);
        }
    }

    
    while (!ops.empty()) {
        double b = values.top(); values.pop();
        double a = values.top(); values.pop();
        char op = ops.top(); ops.pop();

        switch(op) {
            case '+': values.push(a + b); break;
            case '-': values.push(a - b); break;
            case '*': values.push(a * b); break;
            case '/': values.push(a / b); break;
        }
    }
    return values.top();
}


void addSymbol(string var, string expr) {
    double result = evaluateExpression(expr);
    symbolTable[var] = {expr, result};
}

void displaySymbolTable() {
    cout << "\nSymbol Table:\n";
    cout << "------------------------------------\n";
    cout << "Variable\tExpression\tValue\n";
    cout << "------------------------------------\n";
    for (const auto& pair : symbolTable) {
        cout << pair.first << "\t\t" << pair.second.expression << "\t\t" << pair.second.value << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of expressions: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; ++i) {
        string line;
        cout << "Enter expression (e.g. a = 3 + 4 * 2): ";
        getline(cin, line);

        size_t pos = line.find('=');
        if (pos != string::npos) {
            string var = line.substr(0, pos);
            string expr = line.substr(pos + 1);
            
            // remove extra spaces
            var.erase(remove(var.begin(), var.end(), ' '), var.end());
            expr.erase(remove(expr.begin(), expr.end(), ' '), expr.end());

            addSymbol(var, expr);
        } else {
            cout << "Invalid expression format!\n";
        }
    }

    displaySymbolTable();
    return 0;
}
