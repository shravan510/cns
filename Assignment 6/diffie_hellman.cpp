#include <iostream>
#include <cmath>
using namespace std;

// Function to compute (base^exp) % mod
long long int power(long long int base, long long int exp, long long int mod) {
    long long int res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            res = (res * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return res;
}

int main() {
    cout << "Diffie-Hellman Key Exchange Algorithm\n";
    long long int P, G, a, b;
    
    cout << "Enter a prime number P: ";
    cin >> P;
    cout << "Enter a generator number g (" << P << "): ";
    cin >> G;
    
    cout << "Enter the private key foantir Alice (a): ";
    cin >> a;
    long long int x = power(G, a, P);
    cout << "The Value of Public Key(Ya) for Alice is " << x << endl; 
    
    cout << "Enter the private key for Bob (b): ";
    cin >> b;
    long long int y = power(G, b, P);
    cout << "The Value of Public Key(Yb) for Bob is " << y << endl; 
    
    long long int ka = power(y, a, P);
    long long int kb = power(x, b, P);
    
    cout << "\nSecret key for Alice is: " << ka << endl;
    cout << "Secret key for Bob is: " << kb << endl;
    
    if (ka == kb) {
        cout << "\nSuccess: Both shared secrets match!" << endl;
    } else {
        cout << "\nError: Shared secrets do not match!" << endl;
    }
    
    return 0;
}
