#include <iostream>
#include <map>
#include <vector>
#include <string>
#include<algorithm>

using namespace std;


struct Matrix {
    vector<vector<int>> data;
    int rows;
    int cols;
};


map<string, Matrix> symbolTable;


Matrix inputMatrix() {
    int r, c;
    cout << "Enter number of rows and columns: ";
    cin >> r >> c;

    Matrix mat;
    mat.rows = r;
    mat.cols = c;
    mat.data.resize(r, vector<int>(c));

    cout << "Enter matrix elements:\n";
    for (int i = 0; i < r; i++)
        for (int j = 0; j < c; j++)
            cin >> mat.data[i][j];

    return mat;
}


Matrix multiplyMatrix(const Matrix& A, const Matrix& B) {
    Matrix result;
    result.rows = A.rows;
    result.cols = B.cols;
    result.data.resize(result.rows, vector<int>(result.cols, 0));

    for (int i = 0; i < A.rows; i++) {
        for (int j = 0; j < B.cols; j++) {
            for (int k = 0; k < A.cols; k++) {
                result.data[i][j] += A.data[i][k] * B.data[k][j];
            }
        }
    }
    return result;
}


void displayMatrix(const Matrix& mat) {
    for (int i = 0; i < mat.rows; i++) {
        for (int j = 0; j < mat.cols; j++) {
            cout << mat.data[i][j] << " ";
        }
        cout << endl;
    }
}


void displaySymbolTable() {
    cout << "\n--- Symbol Table ---\n";
    for (const auto& entry : symbolTable) {
        cout << "Matrix " << entry.first << " (" << entry.second.rows << "x" << entry.second.cols << "):\n";
        displayMatrix(entry.second);
        cout << endl;
    }
}

int main() {
    cout << "Matrix Symbol Table Builder\n";
    cout << "Commands:\n";
    cout << " 1. To define matrix: define <name>\n";
    cout << " 2. To multiply: <result> = <A> * <B>\n";
    cout << " 3. Type 'exit' to quit\n";

    string line;

    cin.ignore(); 

    while (true) {
        cout << "\n> ";
        getline(cin, line);

        if (line == "exit") break;

        if (line.find("define") == 0) {
            string name = line.substr(7); 
            Matrix mat = inputMatrix();
            symbolTable[name] = mat;
            cout << "Matrix " << name << " stored successfully.\n";
        } else if (line.find("=") != string::npos && line.find("*") != string::npos) {
            size_t eqPos = line.find('=');
            size_t mulPos = line.find('*');

            string resultVar = line.substr(0, eqPos);
            string leftVar = line.substr(eqPos + 1, mulPos - eqPos - 1);
            string rightVar = line.substr(mulPos + 1);

            // Remove spaces
            resultVar.erase(remove(resultVar.begin(), resultVar.end(), ' '), resultVar.end());
            leftVar.erase(remove(leftVar.begin(), leftVar.end(), ' '), leftVar.end());
            rightVar.erase(remove(rightVar.begin(), rightVar.end(), ' '), rightVar.end());

            if (symbolTable.find(leftVar) == symbolTable.end() || symbolTable.find(rightVar) == symbolTable.end()) {
                cout << "One or both matrices not defined.\n";
                continue;
            }

            Matrix A = symbolTable[leftVar];
            Matrix B = symbolTable[rightVar];

            if (A.cols != B.rows) {
                cout << "Matrix dimensions mismatch for multiplication.\n";
                continue;
            }

            Matrix C = multiplyMatrix(A, B);
            symbolTable[resultVar] = C;
            cout << "Matrix " << resultVar << " stored successfully (Result of " << leftVar << " * " << rightVar << ").\n";
        } else {
            cout << "Invalid command. Try again.\n";
        }
    }

    displaySymbolTable();
    return 0;
}
