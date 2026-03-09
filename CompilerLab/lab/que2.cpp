#include <iostream> 
#include <stack> 
#include <map> 
#include <string> 
#include <iomanip> 
using namespace std; 
 
map<char, map<char, char>> precedence = { 
{'a', {{'a',' '}, {'(', ' '}, {')','>'}, {',','>'}, {'$', '>'}}}, 
{'(', {{'a','<'}, {'(', '<'}, {')','='}, {',','<'}, {'$', '<'}}}, 
{')', {{'a','>'}, {'(', ' '}, {')','>'}, {',','>'}, {'$', '>'}}}, 
{',', {{'a','<'}, {'(', '<'}, {')','>'}, {',','>'}, {'$', '>'}}}, 
{'$', {{'a','<'}, {'(', '<'}, {')',' '}, {',','<'}, {'$', ' '}}} 
}; 
 
char getRelation(char a, char b) { 
if (precedence[a].find(b) != precedence[a].end()) 
return precedence[a][b]; 
return ' '; 
} 
 
char topTerminal(stack<char> st) { 
while (!st.empty()) { 
char x = st.top(); 
if (x == 'a' || x == '(' || x == ')' || x == ',' || x == '$') 
return x; 
st.pop(); 
} 
return '$';  
} 
 
void printStep(stack<char> st, string input, string relation, string action) { 
string s; 
stack<char> temp; 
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
stack<char> st; 
st.push('$'); 
input.push_back('$'); 
 
cout << setw(15) << "STACK" << setw(10) << "REL" << setw(15) << "INPUT" << setw(20) << 
"ACTION" << "\n"; 
cout << "-------------------------------------------------------------\n"; 
 
int i = 0; 
while (true) { 
char a = input[i]; 
char b = topTerminal(st); 
 
char relation = getRelation(b, a); 
 
if (relation == '<' || relation == '=') { 
printStep(st, input.substr(i), string(1, relation), "Shift"); 
st.push(a); 
i++; 
}  
else if (relation == '>') { 
 
if (st.top() == 'a') { 
printStep(st, input.substr(i), ">", "Reduce: a->S"); 
st.pop(); 
st.push('S'); 
}  
else if (st.top() == ')' && st.size() >= 3) { 
st.pop();  
if (st.top() == 'L') { 
st.pop(); 
if (st.top() == '(') { 
printStep(st, input.substr(i), ">", "Reduce: (L)->S"); 
st.pop(); 
st.push('S'); 
} else return false; 
} else return false; 
}  
else if (st.top() == 'S') { 
st.pop(); 
if (!st.empty() && st.top() == ',') { 
st.pop(); 
if (!st.empty() && st.top() == 'L') { 
printStep(st, input.substr(i), ">", "Reduce: L,S->L"); 
st.pop(); 
st.push('L'); 
} else return false; 
} else { 
 
st.push('S');  
} 
}  
else { 
return false; 
} 
continue;  
}  
else if (relation == ' ' && a == '$' && st.top() == 'S' && st.size() == 2) { 
printStep(st, input.substr(i), " ", "ACCEPT"); 
return true; 
}  
else { 
return false; 
} 
} 
} 
 
int main() { 
string input = "(a,(a,a))"; 
if (parse(input)) 
cout << "String \"" << input << "\" is accepted by Grammar S.\n"; 
else 
cout << "String \"" << input << "\" is rejected.\n"; 
return 0; 
} 