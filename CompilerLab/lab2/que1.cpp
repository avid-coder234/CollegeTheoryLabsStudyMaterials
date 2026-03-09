#include <iostream>
#include <stack>
#include <vector>
#include <set>
#include <map>
using namespace std;

int stateId = 0;

struct State {
    int id;
    map<char, vector<State*>> transitions;
};

struct NFA {
    State* start;
    State* accept;
};

int precedence(char op) {
    switch (op) {
        case '*': return 3;
        case '.': return 2;
        case '|': return 1;
        default: return 0;
    }
}

bool isOperator(char c) {
    return c == '*' || c == '.' || c == '|';
}

bool isOperand(char c) {
    return (c >= 'a' && c <= 'z') || (c >= '0' && c <= '1');
}

string insertConcat(string regex) {
    string result;
    for (size_t i = 0; i < regex.length(); ++i) {
        char c1 = regex[i];
        result += c1;
        if (i + 1 < regex.length()) {
            char c2 = regex[i + 1];
            if ((isOperand(c1) || c1 == '*' || c1 == ')') &&
                (isOperand(c2) || c2 == '(')) {
                result += '.';
            }
        }
    }
    return result;
}

string toPostfix(string regex) {
    string postfix;
    stack<char> st;
    for (char c : regex) {
        if (isOperand(c)) {
            postfix += c;
        } else if (c == '(') {
            st.push(c);
        } else if (c == ')') {
            while (!st.empty() && st.top() != '(') {
                postfix += st.top();
                st.pop();
            }
            st.pop();
        } else {
            while (!st.empty() && precedence(st.top()) >= precedence(c)) {
                postfix += st.top();
                st.pop();
            }
            st.push(c);
        }
    }
    while (!st.empty()) {
        postfix += st.top();
        st.pop();
    }
    return postfix;
}

State* newState() {
    State* s = new State();
    s->id = stateId++;
    return s;
}

NFA buildNFA(string postfix) {
    stack<NFA> st;

    for (char c : postfix) {
        if (isOperand(c)) {
            State* s0 = newState();
            State* s1 = newState();
            s0->transitions[c].push_back(s1);
            st.push({s0, s1});
        } else if (c == '*') {
            NFA nfa = st.top(); st.pop();
            State* s0 = newState();
            State* s1 = newState();
            s0->transitions['e'].push_back(nfa.start);
            s0->transitions['e'].push_back(s1);
            nfa.accept->transitions['e'].push_back(nfa.start);
            nfa.accept->transitions['e'].push_back(s1);
            st.push({s0, s1});
        } else if (c == '.') {
            NFA nfa2 = st.top(); st.pop();
            NFA nfa1 = st.top(); st.pop();
            nfa1.accept->transitions['e'].push_back(nfa2.start);
            st.push({nfa1.start, nfa2.accept});
        } else if (c == '|') {
            NFA nfa2 = st.top(); st.pop();
            NFA nfa1 = st.top(); st.pop();
            State* s0 = newState();
            State* s1 = newState();
            s0->transitions['e'].push_back(nfa1.start);
            s0->transitions['e'].push_back(nfa2.start);
            nfa1.accept->transitions['e'].push_back(s1);
            nfa2.accept->transitions['e'].push_back(s1);
            st.push({s0, s1});
        }
    }

    return st.top();
}

void printNFA(State* state, set<int>& visited) {
    if (visited.count(state->id)) return;
    visited.insert(state->id);

    for (map<char, vector<State*>>::iterator it = state->transitions.begin(); it != state->transitions.end(); ++it) {
        char symbol = it->first;
        vector<State*> nextStates = it->second;

        for (State* next : nextStates) {
            cout << "q" << state->id << " --" << symbol << "--> q" << next->id << endl;
            printNFA(next, visited);
        }
    }
}

int main() {
    string infix;
    cout << "Enter infix regular expression: ";
    cin >> infix;

    string withConcat = insertConcat(infix);
    string postfix = toPostfix(withConcat);
    cout << "Postfix expression: " << postfix << endl;

    NFA finalNFA = buildNFA(postfix);

    cout << "\nTransitions in the NFA (Thompson's construction):\n";
    set<int> visited;
    printNFA(finalNFA.start, visited);

    cout << "\nStart State: q" << finalNFA.start->id << endl;
    cout << "Accept State: q" << finalNFA.accept->id << endl;

    return 0;
}
