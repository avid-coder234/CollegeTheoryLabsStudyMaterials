#include <bits/stdc++.h>
using namespace std;

map<string, vector<string>> grammar;
map<string, set<string>> firstSet;

// Function to add to FIRST set without duplicates
void addFirst(string nonTerm, string symbol) {
    if (!symbol.empty())
        firstSet[nonTerm].insert(symbol);
}

// Compute FIRST sets recursively
void computeFirst(string nonTerm) {
    for (string prod : grammar[nonTerm]) {
        if (!isupper(prod[0])) { 
            addFirst(nonTerm, string(1, prod[0]));
        } else {
            if (prod != nonTerm) {
                computeFirst(string(1, prod[0]));
                for (auto x : firstSet[string(1, prod[0])])
                    addFirst(nonTerm, x);
            }
        }
    }
}

// Predictive parsing with step-by-step output
bool parseString(string input, map<pair<string, string>, string> table) {
    stack<string> st;
    st.push("$");
    st.push("S");
    input.push_back('$');
    int i = 0;

    cout << "\n--- Parsing Steps ---\n";
    cout << left << setw(20) << "Stack" << setw(20) << "Input" << "Action\n";
    cout << string(60, '-') << "\n";

    while (!st.empty()) {
        // Convert stack to string for display
        string stackContent;
        {
            stack<string> temp = st;
            vector<string> v;
            while (!temp.empty()) {
                v.push_back(temp.top());
                temp.pop();
            }
            reverse(v.begin(), v.end());
            for (auto &x : v) stackContent += x;
        }

        string remainingInput = input.substr(i);
        string top = st.top();
        char cur = input[i];

        if (top == "$" && cur == '$') {
            cout << left << setw(20) << stackContent << setw(20) << remainingInput << "Accept\n";
            return true;
        }

        if (!isupper(top[0])) {
            if (top[0] == cur) {
                cout << left << setw(20) << stackContent << setw(20) << remainingInput 
                     << "Match '" << cur << "'\n";
                st.pop();
                i++;
            } else {
                cout << left << setw(20) << stackContent << setw(20) << remainingInput << "Error\n";
                return false;
            }
        } else {
            if (table[{top, string(1, cur)}] != "") {
                string prod = table[{top, string(1, cur)}];
                cout << left << setw(20) << stackContent << setw(20) << remainingInput 
                     << top << " -> " << prod << "\n";
                st.pop();
                if (prod != "ε") {
                    for (int j = prod.size() - 1; j >= 0; j--) {
                        st.push(string(1, prod[j]));
                    }
                }
            } else {
                cout << left << setw(20) << stackContent << setw(20) << remainingInput << "Error\n";
                return false;
            }
        }
    }
    return false;
}

int main() {
    // Left recursion eliminated grammar
    grammar["S"] = {"(L)", "a"};
    grammar["L"] = {"SL'"};
    grammar["L'"] = {",SL'", "ε"};

    // Compute FIRST sets
    for (auto &p : grammar)
        computeFirst(p.first);

    cout << "Grammar after eliminating left recursion:\n";
    cout << "S -> ( L ) | a\n";
    cout << "L -> S L'\n";
    cout << "L' -> , S L' | ε\n\n";

    cout << "FIRST sets:\n";
    for (auto &p : firstSet) {
        cout << "FIRST(" << p.first << ") = { ";
        for (auto it = p.second.begin(); it != p.second.end(); ++it) {
            if (it != p.second.begin()) cout << ", ";
            cout << *it;
        }
        cout << " }\n";
    }

    // Predictive Parsing Table (no printing)
    map<pair<string, string>, string> table;
    table[{"S", "("}] = "(L)";
    table[{"S", "a"}] = "a";
    table[{"L", "("}] = "SL'";
    table[{"L", "a"}] = "SL'";
    table[{"L'", ","}] = ",SL'";
    table[{"L'", ")"}] = "ε";
    table[{"L'", "$"}] = "ε";

    // Interactive parsing
    cout << "\nEnter strings to parse (type 'exit' to quit):\n";
    while (true) {
        string s;
        cout << ">> ";
        cin >> s;
        if (s == "exit") break;
        bool res = parseString(s, table);
        cout << (res ? "\n✅ Accepted\n" : "\n❌ Rejected\n");
    }
}
