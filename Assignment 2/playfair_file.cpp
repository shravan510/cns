#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

void createMatrix(string key, char matrix[5][5]) {
    bool present[26] = {false};
    present['J' - 'A'] = true;
    int r = 0, c = 0;
    for (char ch : key) {
        if (isalpha(ch)) {
            ch = toupper(ch);
            if (ch == 'J') ch = 'I';
            if (!present[ch - 'A']) {
                matrix[r][c] = ch;
                present[ch - 'A'] = true;
                c++;
                if (c == 5) {
                    c = 0;
                    r++;
                }
            }
        }
    }
    for (char ch = 'A'; ch <= 'Z'; ch++) {
        if (!present[ch - 'A']) {
            matrix[r][c] = ch;
            present[ch - 'A'] = true;
            c++;
            if (c == 5) {
                c = 0;
                r++;
            }
        }
    }
}

void findPosition(char matrix[5][5], char ch, int &row, int &col) {
    if (ch == 'J') ch = 'I';
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (matrix[i][j] == ch) {
                row = i;
                col = j;
                return;
            }
        }
    }
}

string playfair(string text, string key, bool encrypt) {
    char matrix[5][5];
    createMatrix(key, matrix);

    string cleaned = "";
    for (char ch : text) {
        if (!isspace(ch)) {
            cleaned += toupper(ch);
        }
    }

    string letters = "";
    for (char ch : cleaned) {
        if (isalpha(ch)) {
            letters += (ch == 'J' ? 'I' : ch);
        }
    }

    string formatted = "";
    if (encrypt) {
        for (size_t i = 0; i < letters.length(); i++) {
            formatted += letters[i];
            if (i + 1 < letters.length() && letters[i] == letters[i + 1] && formatted.length() % 2 != 0) {
                formatted += 'X';
            }
        }
        if (formatted.length() % 2 != 0) {
            formatted += 'X';
        }
    } else {
        formatted = letters;
    }

    string processed = "";
    for (size_t i = 0; i < formatted.length(); i += 2) {
        int r1, c1, r2, c2;
        findPosition(matrix, formatted[i], r1, c1);
        findPosition(matrix, formatted[i + 1], r2, c2);

        if (r1 == r2) {
            if (encrypt) {
                processed += matrix[r1][(c1 + 1) % 5];
                processed += matrix[r2][(c2 + 1) % 5];
            } else {
                processed += matrix[r1][(c1 + 4) % 5];
                processed += matrix[r2][(c2 + 4) % 5];
            }
        } else if (c1 == c2) {
            if (encrypt) {
                processed += matrix[(r1 + 1) % 5][c1];
                processed += matrix[(r2 + 1) % 5][c2];
            } else {
                processed += matrix[(r1 + 4) % 5][c1];
                processed += matrix[(r2 + 4) % 5][c2];
            }
        } else {
            processed += matrix[r1][c2];
            processed += matrix[r2][c1];
        }
    }

    string result = "";
    int pIdx = 0;
    for (char ch : cleaned) {
        if (isalpha(ch)) {
            if (pIdx < processed.length()) {
                result += processed[pIdx++];
            }
        } else {
            result += ch;
        }
    }
    while (pIdx < processed.length()) {
        result += processed[pIdx++];
    }

    return result;
}

int main() {
    int choice;
    string key, inputFilename, outputFilename;

    cout << "1. Encrypt\n2. Decrypt\nChoice: ";
    if (!(cin >> choice)) return 1;
    cin.ignore();

    cout << "Key: ";
    getline(cin, key);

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

    string result = playfair(text, key, choice == 1);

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
