#include <iostream>
using namespace std;

int sumEven = 0, sumOdd = 0;

// Recursive function to simulate grammar traversal with SDD & SDT
void ComputeSum(int n) {
    cout << "[Enter ComputeSum(" << n << ")]\n";

    if (n <= 99) {
        // Visit current number
        cout << "Matched number: " << n << endl;

        if (n % 2 == 0) {
            cout << "   [SDD] even.val = " << n << endl;
            sumEven += n;  // SDT action
            cout << "   [SDT] sumEven = " << sumEven << endl;
        } else {
            cout << "   [SDD] odd.val = " << n << endl;
            sumOdd += n;   // SDT action
            cout << "   [SDT] sumOdd = " << sumOdd << endl;
        }

        // Recursive call
        ComputeSum(n + 1);
    }

    cout << "[Exit ComputeSum(" << n << ")]\n";
}

int main() {
    cout << "\n=== Parsing with SDD & SDT Steps (Sum of Even & Odd between 1 and 99) ===\n";
    ComputeSum(1);

    cout << "\nFinal Results:\n";
    cout << "Sum of Even numbers between 1 and 99 = " << sumEven << endl;
    cout << "Sum of Odd numbers between 1 and 99 = " << sumOdd << endl;

    return 0;
}
