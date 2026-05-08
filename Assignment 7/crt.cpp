#include <iostream>
#include <vector>
using namespace std;

int extended_gcd(int a, int b, int &x, int &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    int x1, y1;
    int gcd = extended_gcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return gcd;
}

int multi_inv(int a, int m) {
    int x, y;
    int gcd = extended_gcd(a, m, x, y);
    if (gcd != 1) return -1;
    return (x % m + m) % m;
}

int chinese_remainder_theorem(vector<int> num, vector<int> rem) {
    int prod = 1;
    for (int n : num) {
        prod *= n;
    }
    
    int result = 0;
    for (int i = 0; i < num.size(); i++) {
        int p = prod / num[i];
        result += rem[i] * multi_inv(p, num[i]) * p;
    }
    return result % prod;
}

int main() {
    cout << "Chinese Remainder Theorem\n";
    int n;
    cout << "Enter the number of equations: ";
    cin >> n;
    
    vector<int> num(n);
    vector<int> rem(n);
    
    for (int i = 0; i < n; i++) {
        cout << "Enter modulus " << i + 1 << ": ";
        cin >> num[i];
    }
    
    for (int i = 0; i < n; i++) {
        cout << "Enter remainder " << i + 1 << ": ";
        cin >> rem[i];
    }
    
    int x = chinese_remainder_theorem(num, rem);
    cout << "The solution is x = " << x << endl;
    
    return 0;
}
