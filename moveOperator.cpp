#include <iostream>
#include <string>
using namespace std;

int main() {
    string a = "Hello World!";
    
    string b = a;          // copy
    string c = std::move(a); // move

    cout << "b = " << b << endl; // "Hello World!"
    cout << "c = " << c << endl; // "Hello World!"
    cout << "a = " << a << endl; // usually "" (empty), but unspecified
}
