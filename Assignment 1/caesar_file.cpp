#include <iostream>
#include <fstream>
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
    string inputFilename, outputFilename;

    cout << "1. Encrypt\n2. Decrypt\nChoice: ";
    if (!(cin >> choice)) return 1;
    cin.ignore();

    cout << "Shift amount: ";
    if (!(cin >> shift)) return 1;
    cin.ignore();

    cout << "Input Filename: ";
    getline(cin, inputFilename);

    cout << "Output Filename: ";
    getline(cin, outputFilename);

    ifstream inFile(inputFilename);
    if (!inFile) {
        cout << "Could not open input file." << endl;
        return 1;
    }

    string text = "", line;
    while (getline(inFile, line)) {
        text += line;
    }
    inFile.close();

    string result = caesar(text, shift, choice == 1);

    ofstream outFile(outputFilename);
    if (!outFile) {
        cout << "Could not open output file." << endl;
        return 1;
    }
    
    outFile << result;
    outFile.close();

    cout << "Processed successfully. Saved to " << outputFilename << endl;

    return 0;
}
