#include <iostream>
#include <string>
#include <cstdint>
using namespace std;

long long euclidean_gcd(long long a, long long b) {
    long long  step = 1;
    long long original_a = a;
    long long original_b = b;
    string chain = "gcd(" + to_string(a) + "," + to_string(b) + ")";

    while (b != 0) {
        cout << "step " << step << ":" << endl;
        cout << "a=" << a << " b=" << b << endl;
        long long remainder = a % b;
        cout << "remainder = " << a << "%" << b << "= " << remainder << endl;
        cout << "new values a=" << b << " b=" << remainder << endl;
        
        chain += " -> gcd(" + to_string(b) + "," + to_string(remainder) + ")";
        cout << chain << endl << endl;
        
        long long temp = b;
        b = a % b;
        a = temp;
        step++;
    }
    cout << "GCD(" << original_a << "," << original_b << ")=" << a << "\n\n";
    return a;
}

long long extended_euclidean_gcd_helper(long long a, long long b, long long &x, long long &y, long long step, string chain) {
    cout << "step " << step << ":" << endl;
    cout << "a=" << a << " b=" << b << endl;
    
    if (b == 0) {
        x = 1;
        y = 0;
        cout << "Base case\n";
        cout << "new values x=" << x << " y=" << y << "\n\n";
        return a;
    }
    
    long long remainder = a % b;
    cout << "remainder = " << a << "%" << b << " = " << remainder << endl;
    cout << "new values a=" << b << " b=" << remainder << endl;
    
    chain += " -> gcd(" + to_string(b) + "," + to_string(remainder) + ")";
    cout << chain << "\n\n";
    
    long long x1, y1;
    long long gcd = extended_euclidean_gcd_helper(b, remainder, x1, y1, step + 1, chain);
    
    x = y1;
    y = x1 - (a / b) * y1;
    
    cout << "Backtracking for gcd(" << a << "," << b << "):" << endl;
    cout << "calculated x = " << x << endl;
    cout << "calculated y = " << x1 << " - (" << a << "/" << b << ") * " << y1 << " = " << y << "\n\n";
    
    return gcd;
}

long long extended_euclidean_gcd(long long a, long long b, long long &x, long long &y) {
    string chain = "gcd(" + to_string(a) + "," + to_string(b) + ")";
    return extended_euclidean_gcd_helper(a, b, x, y, 1, chain);
}

int main() {
    long long num1, num2;
    cout << "Enter first number: ";
    cin >> num1;
    cout << "Enter second number: ";
    cin >> num2;
    
    cout << "\n--- Euclidean GCD Steps ---\n";
    long long gcd_e = euclidean_gcd(num1, num2);
    cout << "Euclidean GCD of " << num1 << " and " << num2 << " is: " << gcd_e << "\n\n";
    
    cout << "--- Extended Euclidean GCD Steps ---\n";
    long long x, y;
    long long gcd = extended_euclidean_gcd(num1, num2, x, y);
    cout << "Extended Euclidean GCD: " << gcd << ", x: " << x << ", y: " << y << endl;
    
    return 0;
}
