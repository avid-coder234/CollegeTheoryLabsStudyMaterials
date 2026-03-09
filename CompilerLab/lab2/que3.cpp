#include <iostream>
#include <string>
using namespace std;

bool hasThreeConsecutiveZeros(const string &s) {
    for (size_t i = 0; i + 2 < s.length(); ++i) {
        if (s[i] == '0' && s[i + 1] == '0' && s[i + 2] == '0') {
            return true;
        }
    }
    return false;
}

int main() {
    string input;
    cout << "Enter a string : ";
    cin >> input;

    if (hasThreeConsecutiveZeros(input)) {
        cout << "Accepted " << endl;
    } else {
        cout << "Rejected " << endl;
    }

    return 0;
}
