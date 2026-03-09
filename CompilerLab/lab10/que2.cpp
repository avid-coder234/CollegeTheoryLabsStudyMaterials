#include <bits/stdc++.h>
using namespace std;

struct Node {
    string val;
    Node* left;
    Node* right;
    Node(string v) : val(v), left(nullptr), right(nullptr) {}
};

int tempCount = 1;

struct Quadruple {
    string op, arg1, arg2, res;
};

vector<Quadruple> quads;
vector<tuple<string,string,string>> triples;
vector<int> indirTriples;


Node* buildSyntaxTree() {
    Node* b = new Node("b");
    Node* c = new Node("c");
    Node* t1 = new Node("+");
    t1->left = b;
    t1->right = c;

    Node* t2 = new Node("-"); 
    t2->left = t1;

    Node* a = new Node("a");
    Node* root = new Node("+");
    root->left = a;
    root->right = t2;

    return root;
}


string generate(Node* node) {
    if (!node->left && !node->right)
        return node->val;

    string arg1 = node->left ? generate(node->left) : "";
    string arg2 = node->right ? generate(node->right) : "";

    string temp = "t" + to_string(tempCount++);

    if (node->val == "-") { 
        quads.push_back({"-", arg1, "-", temp});
        triples.push_back(make_tuple("-", arg1, "-"));
    } else {
        quads.push_back({node->val, arg1, arg2, temp});
        triples.push_back(make_tuple(node->val, arg1, arg2));
    }

    indirTriples.push_back(triples.size() - 1);
    return temp;
}


void generateDOT(Node* node, ofstream &dot) {
    if (!node) return;
    dot << "  \"" << node << "\" [label=\"" << node->val << "\"];\n";
    if (node->left) {
        dot << "  \"" << node << "\" -> \"" << node->left << "\";\n";
        generateDOT(node->left, dot);
    }
    if (node->right) {
        dot << "  \"" << node << "\" -> \"" << node->right << "\";\n";
        generateDOT(node->right, dot);
    }
}

int main() {
    Node* root = buildSyntaxTree();
    string result = generate(root);

    cout << "Quadruples:\n";
    for (size_t i = 0; i < quads.size(); i++) {
        cout << "(" << quads[i].op << ", " << quads[i].arg1 << ", " << quads[i].arg2 << ", " << quads[i].res << ")\n";
    }

    cout << "\nTriples:\n";
    for (size_t i = 0; i < triples.size(); i++) {
        string op = get<0>(triples[i]);
        string arg1 = get<1>(triples[i]);
        string arg2 = get<2>(triples[i]);
        cout << i << ": (" << op << ", " << arg1 << ", " << arg2 << ")\n";
    }

    cout << "\nIndirect Triples:\n";
    for (size_t i = 0; i < indirTriples.size(); i++)
        cout << i << ": " << indirTriples[i] << "\n";

    
    ofstream dot("syntax_tree.dot");
    dot << "digraph SyntaxTree {\n";
    dot << "  node [shape=circle, style=filled, color=lightgreen];\n";
    generateDOT(root, dot);
    dot << "}\n";
    dot.close();

    cout << "\nSyntax tree written to syntax_tree.dot (use Graphviz to render)\n";
    cout << "Example: dot -Tpng syntax_tree.dot -o syntax_tree.png\n";

    return 0;
}
