#include <iostream>
#include <string>
using namespace std;
bool isAccepted(const string &input) {
    int i = 0;
    int n = input.length();

    while (i < n) {
        while (i + 1 < n && input[i] == '0' && input[i + 1] == '0') {
            i += 2;
        }

        if (i + 1 < n && input[i] == '1' && input[i + 1] == '1') {
            i += 2;
        } else {
            return false;
        }
    }

    return true;
}
int main() {
    string test;
    cout << "Enter the string: ";
    cin >> test;

    if (isAccepted(test)) {
        cout << "String is accepted" << endl;
    } else {
        cout << "String is NOT accepted " << endl;
    }

    return 0;
}
