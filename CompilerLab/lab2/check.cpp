#include<iostream>
#include<sstream>
using namespace std;

int main(){

    /*string str;
    getline(cin , str);*/

    // String to Integer 

    string str = "123";
    int num;

    stringstream ss(str);
    ss >> num;

    cout << num << endl;

    // Integer to String

    int x = 42;
    stringstream ss;
    ss << x;
    string str2 = ss.str();

    
}