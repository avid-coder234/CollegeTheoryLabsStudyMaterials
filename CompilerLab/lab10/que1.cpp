#include <bits/stdc++.h>
using namespace std;

struct Node {
    string op;            
    int left, right;      
    int valNum;           
};

map<tuple<string, int, int>, int> dagMap;
vector<Node> dag;
int nextValNum = 1;

int makeNode(string op, int left, int right) {
    tuple<string, int, int> key = {op, left, right};
    if (dagMap.count(key)) {
        return dagMap[key];
    } else {
        Node n{op, left, right, nextValNum};
        dag.push_back(n);
        dagMap[key] = nextValNum;
        return nextValNum++;
    }
}

int parseExpr(string expr) {
    stack<int> vals;
    stack<char> ops;

    auto applyOp = [&](char op) {
        int r = vals.top(); vals.pop();
        int l = vals.top(); vals.pop();
        int id = makeNode(string(1, op), l, r);
        vals.push(id);
    };

    for (int i = 0; i < expr.size(); i++) {
        if (expr[i] == ' ') continue;

        if (isalnum(expr[i])) {
            string var(1, expr[i]);
            vals.push(makeNode(var, -1, -1));
        }
        else if (expr[i] == '(') {
            ops.push('(');
        }
        else if (expr[i] == ')') {
            while (!ops.empty() && ops.top() != '(') {
                applyOp(ops.top());
                ops.pop();
            }
            ops.pop();
        }
        else if (expr[i] == '+') {
            while (!ops.empty() && ops.top() == '+') {
                applyOp(ops.top());
                ops.pop();
            }
            ops.push(expr[i]);
        }
    }

    while (!ops.empty()) {
        applyOp(ops.top());
        ops.pop();
    }

    return vals.top();
}

int main() {
    string expr;
    cout << "Enter expression: ";
    getline(cin, expr);

    dag.clear();
    dagMap.clear();
    nextValNum = 1;

    int root = parseExpr(expr);

    cout << "\nDAG Nodes (Value Numbers):\n";
    for (auto &n : dag) {
        cout << "ValNum " << n.valNum << ": ";
        if (n.left == -1 && n.right == -1)
            cout << n.op;
        else
            cout << n.op << " (" << n.left << ", " << n.right << ")";
        cout << "\n";
    }

    cout << "\nRoot Expression Value Number: " << root << "\n";

    ofstream dot("dag.dot");
    dot << "digraph DAG {\n";
    dot << "  node [shape=circle, style=filled, color=lightblue];\n";

    for (auto &n : dag) {
        dot << "  " << n.valNum << " [label=\"" << n.op << "\\nV" << n.valNum << "\"];\n";
        if (n.left != -1) dot << "  " << n.valNum << " -> " << n.left << ";\n";
        if (n.right != -1) dot << "  " << n.valNum << " -> " << n.right << ";\n";
    }

    dot << "}\n";
    dot.close();

    cout << "\nDAG written to dag.dot (use Graphviz to render)\n";
    cout << "Example: dot -Tpng dag.dot -o dag.png\n";
    return 0;
}
