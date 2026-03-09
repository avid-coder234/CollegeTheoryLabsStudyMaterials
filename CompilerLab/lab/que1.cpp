#include <iostream> 
#include <stack> 
#include <map> 
#include <string> 
#include <iomanip> 
using namespace std; 
map<string, map<string, char>> precedence = { 
{"id", {{"id", ' '}, {"+", '>'}, {"*", '>'}, {"$", '>'}}}, 
{"+", {{"id", '<'}, {"+", '>'}, {"*", '<'}, {"$", '>'}}}, 
{"*", {{"id", '<'}, {"+", '>'}, {"*", '>'}, {"$", '>'}}}, 
{"$", {{"id", '<'}, {"+", '<'}, {"*", '<'}, {"$", ' '}}} 
}; 
char getRelation(string a, string b) { 
if (precedence[a].find(b) != precedence[a].end()) 
return precedence[a][b]; 
return ' '; 
} 
 
string topTerminal(stack<string> st) { 
while (!st.empty()) { 
string x = st.top(); 
if (x == "id" || x == "+" || x == "*" || x == "$") 
return x; 
st.pop(); 
} 
return "$";  
} 
 
void printStep(stack<string> st, string input, string relation, string action) { 
string s; 
stack<string> temp; 
while (!st.empty()) { 
temp.push(st.top()); 
st.pop(); 
} 
while (!temp.empty()) { 
s += temp.top(); 
st.push(temp.top()); 
temp.pop(); 
} 
cout << setw(15) << s << setw(10) << relation << setw(15) << input << setw(20) << action << "\n"; 
} 
 
bool parse(string input) { 
stack<string> st; 
st.push("$"); 
input += "$"; 
 
cout << setw(15) << "STACK" << setw(10) << "REL" << setw(15) << "INPUT" << setw(20) << 
"ACTION" << "\n"; 
cout << "-------------------------------------------------------------\n"; 
 
int i = 0; 
while (true) { 
 
string a; 
if (input[i] == 'i' && input[i+1] == 'd') 
a = "id"; 
else 
a = string(1, input[i]); 
 
string b = topTerminal(st); 
 
char relation = getRelation(b, a); 
 
if (relation == '<' || relation == '=') { 
printStep(st, input.substr(i), string(1, relation), "Shift"); 
if (a == "id") { 
st.push("id"); 
i += 2; 
} else { 
st.push(a); 
i++; 
} 
} else if (relation == '>') { 
if (st.top() == "id") { 
printStep(st, input.substr(i), ">", "Reduce: id->E"); 
st.pop(); 
st.push("E"); 
} else if (st.top() == "E") { 
st.pop(); 
if (!st.empty()) { 
string op = st.top(); 
if (op == "+" || op == "*") { 
st.pop(); 
if (!st.empty() && st.top() == "E") { 
printStep(st, input.substr(i), ">", "Reduce: E" + op + "E->E"); 
st.pop(); 
st.push("E"); 
} else return false; 
} else { 
st.push("E"); 
} 
} 
} else { 
return false; 
} 
continue;  
} else if (relation == ' ' && a == "$" && st.top() == "E" && st.size() == 2) { 
printStep(st, input.substr(i), " ", "ACCEPT"); 
return true; 
} else { 
return false; 
} 
} 
} 
int main() { 
string input = "id+id*id"; 
if (parse(input)) 
cout << "String \"" << input << "\" is accepted by Grammar G.\n"; 
else 
cout << "String \"" << input << "\" is rejected.\n"; 
return 0; 
}