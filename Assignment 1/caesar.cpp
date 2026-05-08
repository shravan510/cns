#include <iostream>
#include <string>
#include <cctype>

using namespace std;

string caesar(string text, int shift, bool encrypt) {
    string cleaned = "";
    for (char ch : text) {
        if (!isspace(ch)) {
            cleaned += toupper(ch);
        }
    }

    if (!encrypt) {
        shift = 26 - (shift % 26);
    } else {
        shift = shift % 26;
    }

    string result = "";
    for (char ch : cleaned) {
        if (isalpha(ch)) {
            result += (char)((ch - 'A' + shift) % 26 + 'A');
        } else {
            result += ch;
        }
    }

    return result;
}

int main() {
    int choice;
    int shift;
    string text;

    cout << "1. Encrypt\n2. Decrypt\nChoice: ";
    if (!(cin >> choice)) return 1;
    cin.ignore();

    cout << "Shift amount: ";
    if (!(cin >> shift)) return 1;
    cin.ignore();

    cout << "Text: ";
    getline(cin, text);

    string result = caesar(text, shift, choice == 1);
    cout << "Result: " << result << endl;

    return 0;
}
