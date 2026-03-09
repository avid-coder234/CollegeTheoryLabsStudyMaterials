#include <bits/stdc++.h> 
using namespace std; 
 
struct Production { 
    string lhs; 
    vector<string> rhs; 
    string toString() const { 
        string s = lhs + " ->"; 
        for (auto &x: rhs) s += " " + x; 
        return s; 
    } 
}; 
 
struct Item { 
    int p; // production index 
    int dot; 
    bool operator<(Item const &o) const { 
        if (p != o.p) return p < o.p; 
        return dot < o.dot; 
    } 
    bool operator==(Item const &o) const { 
        return p == o.p && dot == o.dot; 
    } 
}; 
 
vector<Production> prods; 
set<string> nonterminals, terminals; 
unordered_map<string, set<string>> FIRST, FOLLOW; 
 
bool is_nonterm(const string &s) { return nonterminals.count(s) > 0; } 
bool is_term(const string &s) { return (terminals.count(s) > 0) || (s == "$"); } 
 
set<string> first_of_seq(const vector<string> &seq, int start) { 
    set<string> res; 
    bool nullable_prefix = true; 
    for (int i = start; i < (int)seq.size() && nullable_prefix; ++i) { 
        string X = seq[i]; 
        if (!is_nonterm(X)) { 
            res.insert(X); 
            nullable_prefix = false; 
        } else { 
            for (auto &t: FIRST[X]) if (t != "ε") res.insert(t); 
            if (!FIRST[X].count("ε")) nullable_prefix = false; 
        } 
    } 
    if (nullable_prefix) res.insert("ε"); 
    return res; 
} 
 
void compute_FIRST() { 
    for (auto &t : terminals) FIRST[t].insert(t); 
    for (auto &A : nonterminals) FIRST[A];  
    bool changed = true; 
    while (changed) { 
        changed = false; 
        for (auto &P : prods) { 
            auto old = FIRST[P.lhs]; 
            auto seq = first_of_seq(P.rhs, 0); 
            for (auto &x: seq) { 
                if (x == "ε") continue; 
                if (!FIRST[P.lhs].count(x)) { 
                    FIRST[P.lhs].insert(x); 
                    changed = true; 
                } 
            } 
        } 
    } 
} 
 
void compute_FOLLOW() { 
    for (auto &A : nonterminals) FOLLOW[A]; 
    FOLLOW[prods[0].lhs].insert("$"); 
    bool changed = true; 
    while (changed) { 
        changed = false; 
        for (auto &P : prods) { 
            for (int i = 0; i < (int)P.rhs.size(); ++i) { 
                string B = P.rhs[i]; 
                if (!is_nonterm(B)) continue; 
                auto seqfirst = first_of_seq(P.rhs, i+1); 
                for (auto &t : seqfirst) { 
                    if (t == "ε") continue; 
                    if (!FOLLOW[B].count(t)) { FOLLOW[B].insert(t); changed = true; } 
                } 
                if (seqfirst.count("ε") || i+1 == (int)P.rhs.size()) { 
                    for (auto &f : FOLLOW[P.lhs]) { 
                        if (!FOLLOW[B].count(f)) { FOLLOW[B].insert(f); changed = true; } 
                    } 
                } 
            } 
        } 
    } 
} 
 
set<Item> closure(const set<Item> &I) { 
    set<Item> C = I; 
    bool added = true; 
    while (added) { 
        added = false; 
        vector<Item> toAdd; 
        for (auto it : C) { 
            auto &P = prods[it.p]; 
            if (it.dot < (int)P.rhs.size()) { 
                string B = P.rhs[it.dot]; 
                if (is_nonterm(B)) { 
                    for (int j = 0; j < (int)prods.size(); ++j) { 
                        if (prods[j].lhs == B) { 
                            Item newIt{j, 0}; 
                            if (!C.count(newIt)) toAdd.push_back(newIt); 
                        } 
                    } 
                } 
            } 
        } 
        for (auto &it : toAdd) if (!C.count(it)) { C.insert(it); added = true; } 
    } 
    return C; 
} 
 
set<Item> goto_set(const set<Item> &I, const string &X) { 
    set<Item> J; 
    for (auto it : I) { 
        auto &P = prods[it.p]; 
        if (it.dot < (int)P.rhs.size() && P.rhs[it.dot] == X) { 
            J.insert(Item{it.p, it.dot + 1}); 
        } 
    } 
    return closure(J); 
} 
 
int main() { 
    ios::sync_with_stdio(false); 
    cin.tie(nullptr); 
 
    prods.clear(); 
    prods.push_back({"S'", {"E"}}); 
    prods.push_back({"E", {"E", "+", "T"}}); 
    prods.push_back({"E", {"T"}}); 
    prods.push_back({"T", {"T", "*", "F"}}); 
    prods.push_back({"T", {"F"}}); 
    prods.push_back({"F", {"(", "E", ")"}});  
    prods.push_back({"F", {"id"}});  
 
    nonterminals.clear(); terminals.clear(); 
    for (auto &P: prods) nonterminals.insert(P.lhs); 
    for (auto &P: prods) for (auto &s: P.rhs) { 
        if (!nonterminals.count(s)) terminals.insert(s); 
    } 
    for (auto &nt: nonterminals) if (terminals.count(nt)) terminals.erase(nt); 
 
    compute_FIRST(); 
    compute_FOLLOW(); 
 
    cout << "FIRST sets:\n"; 
    vector<string> ntv(nonterminals.begin(), nonterminals.end()); 
    sort(ntv.begin(), ntv.end()); 
    for (auto &A: ntv) { 
        cout << " FIRST(" << A << ") = { "; 
        vector<string> vals(FIRST[A].begin(), FIRST[A].end()); 
        sort(vals.begin(), vals.end()); 
        for (int i=0;i<vals.size();++i) cout << vals[i] << (i+1<vals.size() ? ", " : " "); 
        cout << "}\n"; 
    } 
    cout << "\nFOLLOW sets:\n"; 
    for (auto &A: ntv) { 
        cout << " FOLLOW(" << A << ") = { "; 
        vector<string> vals(FOLLOW[A].begin(), FOLLOW[A].end()); 
        sort(vals.begin(), vals.end()); 
        for (int i=0;i<vals.size();++i) cout << vals[i] << (i+1<vals.size() ? ", " : " "); 
        cout << "}\n"; 
    } 
 
    vector< set<Item> > C; 
    map< set<Item>, int > state_id; 
    set<Item> I0; I0.insert(Item{0,0}); 
    I0 = closure(I0); 
    C.push_back(I0); state_id[I0] = 0; 
    queue<int> q; q.push(0); 
    map<pair<int,string>, int> transitions; 
 
    while (!q.empty()) { 
        int i = q.front(); q.pop(); 
        set<string> symbols; 
        for (auto it : C[i]) { 
            auto &P = prods[it.p]; 
            if (it.dot < (int)P.rhs.size()) symbols.insert(P.rhs[it.dot]); 
        } 
        for (auto &X : symbols) { 
            set<Item> J = goto_set(C[i], X); 
            if (J.empty()) continue; 
            if (!state_id.count(J)) { 
                int nid = (int)C.size(); 
                C.push_back(J); 
                state_id[J] = nid; 
                q.push(nid); 
            } 
            int j = state_id[J]; 
            transitions[{i,X}] = j; 
        } 
    } 
 
    cout << "\nCanonical LR(0) Collection (Total states = " << C.size() << "):\n\n"; 
    for (int i=0;i<C.size();++i) { 
        cout << "I" << i << ":\n"; 
        vector<Item> items(C[i].begin(), C[i].end()); 
        sort(items.begin(), items.end()); 
        for (auto &it : items) { 
            auto &P = prods[it.p]; 
            cout << "  (" << it.p << ") " << P.lhs << " ->"; 
            for (int k=0;k<=P.rhs.size();++k) { 
                if (k == it.dot) cout << " ."; 
                if (k < (int)P.rhs.size()) cout << " " << P.rhs[k]; 
            } 
            cout << "\n"; 
        } 
        cout << "\n"; 
    } 
 
    struct Act { char t; int num; };  
    map<pair<int,string>, Act> ACTION; 
    map<pair<int,string>, int> GOTO; 
 
    for (int i=0;i<C.size();++i) { 
        for (auto it : C[i]) { 
            auto &P = prods[it.p]; 
            if (it.dot < (int)P.rhs.size()) { 
                string a = P.rhs[it.dot]; 
                if (is_term(a)) { 
                    auto ittr = transitions.find({i,a}); 
                    if (ittr != transitions.end()) { 
                        ACTION[{i,a}] = {'s', ittr->second}; 
                    } 
                } else { 
                    auto ittr = transitions.find({i,a}); 
                    if (ittr != transitions.end()) { 
                        GOTO[{i,a}] = ittr->second; 
                    } 
                } 
            } else { 
                if (P.lhs == "S'") { 
                    ACTION[{i,"$"}] = {'a',0}; 
                } else { 
                    for (auto &b : FOLLOW[P.lhs]) { 
                        auto key = make_pair(i,b); 
                        if (ACTION.count(key)) { 
                            auto prev = ACTION[key]; 
                            if (!(prev.t == 'r' && prev.num == it.p)) { 
                                cerr << "Conflict at state " << i << " symbol " << b << "\n"; 
                            } 
                        } 
                        ACTION[key] = {'r', it.p}; 
                    } 
                } 
            } 
        } 
    } 
 
    cout << "\nACTION and GOTO tables:\n"; 
    vector<string> term_list(terminals.begin(), terminals.end()); 
    sort(term_list.begin(), term_list.end()); 
    term_list.push_back("$"); 
    vector<string> nt_list(nonterminals.begin(), nonterminals.end()); 
    sort(nt_list.begin(), nt_list.end()); 
 
    cout << setw(6) << "State"; 
    for (auto &t: term_list) cout << setw(10) << t; 
    for (auto &nt: nt_list) cout << setw(8) << nt; 
    cout << "\n"; 
    cout << string(6 + term_list.size()*10 + nt_list.size()*8, '-') << "\n"; 
 
    for (int i=0;i<C.size();++i) { 
        cout << setw(6) << i; 
        for (auto &t: term_list) { 
            string cell = ""; 
            auto it = ACTION.find({i,t}); 
            if (it != ACTION.end()) { 
                if (it->second.t == 's') cell = "s" + to_string(it->second.num); 
                else if (it->second.t == 'r') { 
                    cell = "r" + to_string(it->second.num); 
                } else if (it->second.t == 'a') cell = "acc"; 
                else cell = "?"; 
            } 
            cout << setw(10) << cell; 
        } 
        for (auto &A: nt_list) { 
            string cell = ""; 
            auto it = GOTO.find({i,A}); 
            if (it != GOTO.end()) cell = to_string(it->second); 
            cout << setw(8) << cell; 
        } 
        cout << "\n"; 
    } 
 
    auto tokenize = [&](const string &s)->vector<string> { 
        vector<string> toks; 
        for (size_t i=0;i<s.size();) { 
            if (isspace((unsigned char)s[i])) { ++i; continue; } 
            if (isalpha((unsigned char)s[i])) { 
                size_t j = i; 
                while (j < s.size() && isalnum((unsigned char)s[j])) ++j; 
                toks.push_back("id"); 
                i = j; 
            } else { 
                toks.push_back(string(1, s[i])); 
                ++i; 
            } 
        } 
        toks.push_back("$"); 
        return toks; 
    }; 
 
    auto print_stack_line = [&](const vector<int> &states, const vector<string> &syms)->string { 
        string out; 
        out += to_string(states[0]); 
        for (int i=0; i<syms.size(); ++i) { 
            out += " "; 
            out += syms[i]; 
            out += " "; 
            out += to_string(states[i+1]); 
        } 
        return out; 
    }; 
 
    auto parse_with_trace = [&](const string &input) { 
        cout << "\n=== Parsing input: " << input << " ===\n"; 
        auto tokens = tokenize(input); 
        vector<int> stateStack; stateStack.push_back(0); 
        vector<string> symbolStack; 
        int ip = 0; 
        cout << left << setw(40) << "Stack (state interleaved)" << setw(30) << "Input" << "Action\n"; 
        cout << string(90,'-') << "\n"; 
        while (true) { 
            int s = stateStack.back(); 
            string a = tokens[ip]; 
            string rem; 
            for (int k=ip;k<tokens.size();++k) { rem += tokens[k]; if (k+1<tokens.size()) rem += " "; } 
            auto it = ACTION.find({s,a}); 
            if (it == ACTION.end()) { 
                cout << setw(40) << print_stack_line(stateStack, symbolStack) << setw(30) << rem << "ERROR (no action)\n"; 
                cout << "Parsing error at symbol '" << a << "'\n"; 
                return; 
            } 
 
            auto act = it->second; 
            if (act.t == 's') { 
                cout << setw(40) << print_stack_line(stateStack, symbolStack) << setw(30) << rem << "Shift " << act.num << "\n"; 
                symbolStack.push_back(a); 
                stateStack.push_back(act.num); 
                ++ip; 
            } else if (act.t == 'r') { 
                int pidx = act.num; 
                auto &P = prods[pidx]; 
                string prodStr = P.lhs + " ->"; 
                for (auto &x: P.rhs) prodStr += " " + x; 
                cout << setw(40) << print_stack_line(stateStack, symbolStack) << setw(30) << rem 
                     << "Reduce by (" << pidx << ") " << prodStr << "\n"; 
                int k = (int)P.rhs.size(); 
                for (int m=0;m<k;++m) { 
                    if (!symbolStack.empty()) symbolStack.pop_back(); 
                    if (stateStack.size() > 1) stateStack.pop_back(); 
                } 
                int tstate = stateStack.back(); 
                auto itg = GOTO.find({tstate, P.lhs}); 
                if (itg == GOTO.end()) { 
                    cout << "Parsing error: no GOTO from state " << tstate << " on " << P.lhs << "\n"; 
                    return; 
                } 
                int g = itg->second; 
                symbolStack.push_back(P.lhs); 
                stateStack.push_back(g); 
            } else if (act.t == 'a') { 
                cout << setw(40) << print_stack_line(stateStack, symbolStack) << setw(30) << rem << "Accept\n"; 
                cout << "Input accepted.\n"; 
                return; 
            } else { 
                cout << setw(40) << print_stack_line(stateStack, symbolStack) << setw(30) << rem << "UNKNOWN ACTION\n"; 
                return; 
            } 
        } 
    }; 
 
    vector<string> tests = { 
        "id*id+id", 
        "(id+id)*id", 
        "(id*id)+(id*id)+id" 
    }; 
    for (auto &t : tests) parse_with_trace(t); 
 
    return 0; 
} 
