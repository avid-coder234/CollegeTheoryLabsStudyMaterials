#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cout << "Enter a string : ";
    cin >> s;

    for (char c : s) {
        if (c != 'a' && c != 'b') {
            cout << "Rejected " << endl;
            return 0;
        }
    }

    if (s.length() % 7 == 0) {
        cout << "Accepted" << endl;
    } else {
        cout << "Rejected" << endl;
    }

    return 0;
}
