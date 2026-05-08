#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

// This implementation uses small primes for educational purposes.
long long int power(long long int base, long long int exp, long long int mod) {
    long long int res = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1) res = (res * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return res;
}

int mod_inverse(int a, int m) {
    int m0 = m, t, q;
    int x0 = 0, x1 = 1;
    if (m == 1) return 0;
    while (a > 1) {
        q = a / m;
        t = m;
        m = a % m, a = t;
        t = x0;
        x0 = x1 - q * x0;
        x1 = t;
    }
    if (x1 < 0) x1 += m0;
    return x1;
}

// Very basic hash function simulating message hash mod q
int get_hash(string msg, int q) {
    long long int h = 0;
    for (char c : msg) {
        h = (h * 31 + c) % q;
    }
    return h;
}

int main() {
    srand(time(0));
    cout << "Digital Signature Standard (DSS) Demo\n";
    
    int p = 23, q = 11, h = 2; // Parameters
    int g = power(h, (p - 1) / q, p);
    int x = rand() % (q - 1) + 1; // private key
    int y = power(g, x, p); // public key
    
    cout << "\n--- Generating Keys ---\n";
    cout << "Public Parameters (p, q, g, y): (" << p << ", " << q << ", " << g << ", " << y << ")\n";
    cout << "Private Key (x): " << x << "\n";
    
    string message;
    cout << "\nEnter a message to sign: ";
    getline(cin, message);
    
    cout << "\n--- Signing Message ---\n";
    int msg_hash = get_hash(message, q);
    int k = rand() % (q - 1) + 1;
    
    int r = power(g, k, p) % q;
    int k_inv = mod_inverse(k, q);
    int s = (k_inv * (msg_hash + x * r)) % q;
    
    cout << "Signature (r, s): (" << r << ", " << s << ")\n";
    
    cout << "\n--- Verifying Signature ---\n";
    bool isValid = false;
    if (r > 0 && r < q && s > 0 && s < q) {
        int w = mod_inverse(s, q);
        int msg_hash_ver = get_hash(message, q);
        int u1 = (msg_hash_ver * w) % q;
        int u2 = (r * w) % q;
        int v = ((power(g, u1, p) * power(y, u2, p)) % p) % q;
        if (v == r) {
            isValid = true;
        }
    }
    
    cout << "Is Valid Signature?: " << (isValid ? "True" : "False") << "\n";
    return 0;
}
