#include <iostream>
#include <vector>
#include <string>

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::vector;
using std::getline;

// S-box
static const unsigned char sbox[256] = {
    0x63, 0x7c, 0x77, 0x7b, 0xf2, 0x6b, 0x6f, 0xc5, 0x30, 0x01, 0x67, 0x2b, 0xfe, 0xd7, 0xab, 0x76,
    0xca, 0x82, 0xc9, 0x7d, 0xfa, 0x59, 0x47, 0xf0, 0xad, 0xd4, 0xa2, 0xaf, 0x9c, 0xa4, 0x72, 0xc0,
    0xb7, 0xfd, 0x93, 0x26, 0x36, 0x3f, 0xf7, 0xcc, 0x34, 0xa5, 0xe5, 0xf1, 0x71, 0xd8, 0x31, 0x15,
    0x04, 0xc7, 0x23, 0xc3, 0x18, 0x96, 0x05, 0x9a, 0x07, 0x12, 0x80, 0xe2, 0xeb, 0x27, 0xb2, 0x75,
    0x09, 0x83, 0x2c, 0x1a, 0x1b, 0x6e, 0x5a, 0xa0, 0x52, 0x3b, 0xd6, 0xb3, 0x29, 0xe3, 0x2f, 0x84,
    0x53, 0xd1, 0x00, 0xed, 0x20, 0xfc, 0xb1, 0x5b, 0x6a, 0xcb, 0xbe, 0x39, 0x4a, 0x4c, 0x58, 0xcf,
    0xd0, 0xef, 0xaa, 0xfb, 0x43, 0x4d, 0x33, 0x85, 0x45, 0xf9, 0x02, 0x7f, 0x50, 0x3c, 0x9f, 0xa8,
    0x51, 0xa3, 0x40, 0x8f, 0x92, 0x9d, 0x38, 0xf5, 0xbc, 0xb6, 0xda, 0x21, 0x10, 0xff, 0xf3, 0xd2,
    0xcd, 0x0c, 0x13, 0xec, 0x5f, 0x97, 0x44, 0x17, 0xc4, 0xa7, 0x7e, 0x3d, 0x64, 0x5d, 0x19, 0x73,
    0x60, 0x81, 0x4f, 0xdc, 0x22, 0x2a, 0x90, 0x88, 0x46, 0xee, 0xb8, 0x14, 0xde, 0x5e, 0x0b, 0xdb,
    0xe0, 0x32, 0x3a, 0x0a, 0x49, 0x06, 0x24, 0x5c, 0xc2, 0xd3, 0xac, 0x62, 0x91, 0x95, 0xe4, 0x79,
    0xe7, 0xc8, 0x37, 0x6d, 0x8d, 0xd5, 0x4e, 0xa9, 0x6c, 0x56, 0xf4, 0xea, 0x65, 0x7a, 0xae, 0x08,
    0xba, 0x78, 0x25, 0x2e, 0x1c, 0xa6, 0xb4, 0xc6, 0xe8, 0xdd, 0x74, 0x1f, 0x4b, 0xbd, 0x8b, 0x8a,
    0x70, 0x3e, 0xb5, 0x66, 0x48, 0x03, 0xf6, 0x0e, 0x61, 0x35, 0x57, 0xb9, 0x86, 0xc1, 0x1d, 0x9e,
    0xe1, 0xf8, 0x98, 0x11, 0x69, 0xd9, 0x8e, 0x94, 0x9b, 0x1e, 0x87, 0xe9, 0xce, 0x55, 0x28, 0xdf,
    0x8c, 0xa1, 0x89, 0x0d, 0xbf, 0xe6, 0x42, 0x68, 0x41, 0x99, 0x2d, 0x0f, 0xb0, 0x54, 0xbb, 0x16
};

// Inverse S-box
static const unsigned char rsbox[256] = {
    0x52, 0x09, 0x6a, 0xd5, 0x30, 0x36, 0xa5, 0x38, 0xbf, 0x40, 0xa3, 0x9e, 0x81, 0xf3, 0xd7, 0xfb,
    0x7c, 0xe3, 0x39, 0x82, 0x9b, 0x2f, 0xff, 0x87, 0x34, 0x8e, 0x43, 0x44, 0xc4, 0xde, 0xe9, 0xcb,
    0x54, 0x7b, 0x94, 0x32, 0xa6, 0xc2, 0x23, 0x3d, 0xee, 0x4c, 0x95, 0x0b, 0x42, 0xfa, 0xc3, 0x4e,
    0x08, 0x2e, 0xa1, 0x66, 0x28, 0xd9, 0x24, 0xb2, 0x76, 0x5b, 0xa2, 0x49, 0x6d, 0x8b, 0xd1, 0x25,
    0x72, 0xf8, 0xf6, 0x64, 0x86, 0x68, 0x98, 0x16, 0xd4, 0xa4, 0x5c, 0xcc, 0x5d, 0x65, 0xb6, 0x92,
    0x6c, 0x70, 0x48, 0x50, 0xfd, 0xed, 0xb9, 0xda, 0x5e, 0x15, 0x46, 0x57, 0xa7, 0x8d, 0x9d, 0x84,
    0x90, 0xd8, 0xab, 0x00, 0x8c, 0xbc, 0xd3, 0x0a, 0xf7, 0xe4, 0x58, 0x05, 0xb8, 0xb3, 0x45, 0x06,
    0xd0, 0x2c, 0x1e, 0x8f, 0xca, 0x3f, 0x0f, 0x02, 0xc1, 0xaf, 0xbd, 0x03, 0x01, 0x13, 0x8a, 0x6b,
    0x3a, 0x91, 0x11, 0x41, 0x4f, 0x67, 0xdc, 0xea, 0x97, 0xf2, 0xcf, 0xce, 0xf0, 0xb4, 0xe6, 0x73,
    0x96, 0xac, 0x74, 0x22, 0xe7, 0xad, 0x35, 0x85, 0xe2, 0xf9, 0x37, 0xe8, 0x1c, 0x75, 0xdf, 0x6e,
    0x47, 0xf1, 0x1a, 0x71, 0x1d, 0x29, 0xc5, 0x89, 0x6f, 0xb7, 0x62, 0x0e, 0xaa, 0x18, 0xbe, 0x1b,
    0xfc, 0x56, 0x3e, 0x4b, 0xc6, 0xd2, 0x79, 0x20, 0x9a, 0xdb, 0xc0, 0xfe, 0x78, 0xcd, 0x5a, 0xf4,
    0x1f, 0xdd, 0xa8, 0x33, 0x88, 0x07, 0xc7, 0x31, 0xb1, 0x12, 0x10, 0x59, 0x27, 0x80, 0xec, 0x5f,
    0x60, 0x51, 0x7f, 0xa9, 0x19, 0xb5, 0x4a, 0x0d, 0x2d, 0xe5, 0x7a, 0x9f, 0x93, 0xc9, 0x9c, 0xef,
    0xa0, 0xe0, 0x3b, 0x4d, 0xae, 0x2a, 0xf5, 0xb0, 0xc8, 0xeb, 0xbb, 0x3c, 0x83, 0x53, 0x99, 0x61,
    0x17, 0x2b, 0x04, 0x7e, 0xba, 0x77, 0xd6, 0x26, 0xe1, 0x69, 0x14, 0x63, 0x55, 0x21, 0x0c, 0x7d
};

// Round Constant
static const unsigned char Rcon[11] = {
    0x8d, 0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x1b, 0x36
};

#define Nb 4 

typedef unsigned char byte;

byte xtime(byte x) {
    return ((x << 1) ^ (((x >> 7) & 1) * 0x1b));
}

byte Multiply(byte x, byte y) {
    return (((y & 1) * x) ^
            ((y >> 1 & 1) * xtime(x)) ^
            ((y >> 2 & 1) * xtime(xtime(x))) ^
            ((y >> 3 & 1) * xtime(xtime(xtime(x)))) ^
            ((y >> 4 & 1) * xtime(xtime(xtime(xtime(x))))));
}

void KeyExpansion(byte RoundKey[240], byte Key[32], int Nk, int Nr) {
    for (int i = 0; i < Nk; ++i) {
        RoundKey[(i * 4) + 0] = Key[(i * 4) + 0];
        RoundKey[(i * 4) + 1] = Key[(i * 4) + 1];
        RoundKey[(i * 4) + 2] = Key[(i * 4) + 2];
        RoundKey[(i * 4) + 3] = Key[(i * 4) + 3];
    }
    
    int i = Nk;
    byte tempa[4];
    while (i < Nb * (Nr + 1)) {
        for (int j = 0; j < 4; ++j) {
            tempa[j] = RoundKey[(i - 1) * 4 + j];
        }
        if (i % Nk == 0) {
            byte k = tempa[0];
            tempa[0] = tempa[1];
            tempa[1] = tempa[2];
            tempa[2] = tempa[3];
            tempa[3] = k;
            
            tempa[0] = sbox[tempa[0]];
            tempa[1] = sbox[tempa[1]];
            tempa[2] = sbox[tempa[2]];
            tempa[3] = sbox[tempa[3]];
            
            tempa[0] = tempa[0] ^ Rcon[i/Nk];
        } else if (Nk > 6 && (i % Nk == 4)) {
            tempa[0] = sbox[tempa[0]];
            tempa[1] = sbox[tempa[1]];
            tempa[2] = sbox[tempa[2]];
            tempa[3] = sbox[tempa[3]];
        }
        
        RoundKey[i * 4 + 0] = RoundKey[(i - Nk) * 4 + 0] ^ tempa[0];
        RoundKey[i * 4 + 1] = RoundKey[(i - Nk) * 4 + 1] ^ tempa[1];
        RoundKey[i * 4 + 2] = RoundKey[(i - Nk) * 4 + 2] ^ tempa[2];
        RoundKey[i * 4 + 3] = RoundKey[(i - Nk) * 4 + 3] ^ tempa[3];
        i++;
    }
}

void AddRoundKey(int round, byte state[4][4], byte RoundKey[240]) {
    for (int c = 0; c < 4; ++c) {
        for (int r = 0; r < 4; ++r) {
            state[r][c] ^= RoundKey[(round * Nb * 4) + (c * 4) + r];
        }
    }
}

void SubBytes(byte state[4][4]) {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            state[r][c] = sbox[state[r][c]];
        }
    }
}

void InvSubBytes(byte state[4][4]) {
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            state[r][c] = rsbox[state[r][c]];
        }
    }
}

void ShiftRows(byte state[4][4]) {
    byte temp;
    temp        = state[1][0];
    state[1][0] = state[1][1];
    state[1][1] = state[1][2];
    state[1][2] = state[1][3];
    state[1][3] = temp;
    
    temp        = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = temp;
    temp        = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = temp;
    
    temp        = state[3][3];
    state[3][3] = state[3][2];
    state[3][2] = state[3][1];
    state[3][1] = state[3][0];
    state[3][0] = temp;
}

void InvShiftRows(byte state[4][4]) {
    byte temp;
    temp        = state[1][3];
    state[1][3] = state[1][2];
    state[1][2] = state[1][1];
    state[1][1] = state[1][0];
    state[1][0] = temp;
    
    temp        = state[2][0];
    state[2][0] = state[2][2];
    state[2][2] = temp;
    temp        = state[2][1];
    state[2][1] = state[2][3];
    state[2][3] = temp;
    
    temp        = state[3][0];
    state[3][0] = state[3][1];
    state[3][1] = state[3][2];
    state[3][2] = state[3][3];
    state[3][3] = temp;
}

void MixColumns(byte state[4][4]) {
    for (int c = 0; c < 4; ++c) {
        byte a = state[0][c];
        byte b = state[1][c];
        byte c_val = state[2][c];
        byte d = state[3][c];
        
        byte Tmp = a ^ b ^ c_val ^ d;
        byte Tm  = a ^ b; Tm = xtime(Tm); state[0][c] ^= Tm ^ Tmp;
        Tm  = b ^ c_val;  Tm = xtime(Tm); state[1][c] ^= Tm ^ Tmp;
        Tm  = c_val ^ d;  Tm = xtime(Tm); state[2][c] ^= Tm ^ Tmp;
        Tm  = d ^ a;      Tm = xtime(Tm); state[3][c] ^= Tm ^ Tmp;
    }
}

void InvMixColumns(byte state[4][4]) {
    for (int c = 0; c < 4; ++c) {
        byte a = state[0][c];
        byte b = state[1][c];
        byte c_val = state[2][c];
        byte d = state[3][c];
        
        state[0][c] = Multiply(a, 0x0e) ^ Multiply(b, 0x0b) ^ Multiply(c_val, 0x0d) ^ Multiply(d, 0x09);
        state[1][c] = Multiply(a, 0x09) ^ Multiply(b, 0x0e) ^ Multiply(c_val, 0x0b) ^ Multiply(d, 0x0d);
        state[2][c] = Multiply(a, 0x0d) ^ Multiply(b, 0x09) ^ Multiply(c_val, 0x0e) ^ Multiply(d, 0x0b);
        state[3][c] = Multiply(a, 0x0b) ^ Multiply(b, 0x0d) ^ Multiply(c_val, 0x09) ^ Multiply(d, 0x0e);
    }
}

void Cipher(byte in[16], byte out[16], byte RoundKey[240], int Nr) {
    byte state[4][4];
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            state[r][c] = in[c * 4 + r];
        }
    }
    
    AddRoundKey(0, state, RoundKey);
    for (int round = 1; round < Nr; ++round) {
        SubBytes(state);
        ShiftRows(state);
        MixColumns(state);
        AddRoundKey(round, state, RoundKey);
    }
    SubBytes(state);
    ShiftRows(state);
    AddRoundKey(Nr, state, RoundKey);
    
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            out[c * 4 + r] = state[r][c];
        }
    }
}

void InvCipher(byte in[16], byte out[16], byte RoundKey[240], int Nr) {
    byte state[4][4];
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            state[r][c] = in[c * 4 + r];
        }
    }
    
    AddRoundKey(Nr, state, RoundKey);
    for (int round = Nr - 1; round > 0; --round) {
        InvShiftRows(state);
        InvSubBytes(state);
        AddRoundKey(round, state, RoundKey);
        InvMixColumns(state);
    }
    InvShiftRows(state);
    InvSubBytes(state);
    AddRoundKey(0, state, RoundKey);
    
    for (int r = 0; r < 4; ++r) {
        for (int c = 0; c < 4; ++c) {
            out[c * 4 + r] = state[r][c];
        }
    }
}

string stringToHex(const string& input) {
    static const char hex_digits[] = "0123456789ABCDEF";
    std::string output;
    output.reserve(input.length() * 2);
    for (unsigned char c : input) {
        output.push_back(hex_digits[c >> 4]);
        output.push_back(hex_digits[c & 15]);
    }
    return output;
}

string hexToString(const string& hex) {
    string output = "";
    for (size_t i = 0; i < hex.length(); i += 2) {
        string byteString = hex.substr(i, 2);
        char byte = (char) strtol(byteString.c_str(), NULL, 16);
        output += byte;
    }
    return output;
}

int main() {
    int keySizeChoice = 0;
    while(keySizeChoice != 128 && keySizeChoice != 192 && keySizeChoice != 256) {
        cout << "Enter AES Key Size (128, 192, 256): ";
        if (!(cin >> keySizeChoice)) {
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    cin.ignore();

    int Nk = keySizeChoice / 32;
    int Nr = Nk + 6;
    int keyBytes = keySizeChoice / 8;

    string keyStr;
    cout << "Enter Key (up to " << keyBytes << " characters for AES-" << keySizeChoice << "): ";
    getline(cin, keyStr);
    
    while(keyStr.length() < keyBytes) keyStr += '0'; 
    if(keyStr.length() > keyBytes) keyStr = keyStr.substr(0, keyBytes);
    
    byte key[32];
    for(int i=0; i<keyBytes; i++) {
        key[i] = (byte)keyStr[i];
    }
    
    byte RoundKey[240];
    KeyExpansion(RoundKey, key, Nk, Nr);

    while(true) {
        int choice;
        cout << "\n1. Encrypt\n2. Decrypt\n3. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        cin.ignore();

        if (choice == 1) {
            string plainStr;
            cout << "Enter Plain Text: ";
            getline(cin, plainStr);
            while (plainStr.length() % 16 != 0) plainStr += ' ';

            string cipherHex = "";
            for (size_t i = 0; i < plainStr.length(); i += 16) {
                byte in[16];
                byte out[16];
                for (int j = 0; j < 16; j++) {
                    in[j] = (byte)plainStr[i+j];
                }
                Cipher(in, out, RoundKey, Nr);
                string blockStr = "";
                for(int j=0; j<16; j++) blockStr += (char)out[j];
                cipherHex += stringToHex(blockStr);
            }
            
            cout << "Encrypted Cipher Text (Hex): " << cipherHex << endl;

        } else if (choice == 2) {
            string cipherHex;
            cout << "Enter Cipher Text (from Hex output): ";
            getline(cin, cipherHex);
            
            string cipherStr = hexToString(cipherHex);
            string plainStr = "";
            for (size_t i = 0; i < cipherStr.length(); i += 16) {
                byte in[16];
                byte out[16];
                for (int j = 0; j < 16; j++) {
                    in[j] = (byte)cipherStr[i+j];
                }
                InvCipher(in, out, RoundKey, Nr);
                for(int j=0; j<16; j++) plainStr += (char)out[j];
            }
            
            size_t lastNonSpace = plainStr.find_last_not_of(" ");
            if (lastNonSpace != string::npos) plainStr = plainStr.substr(0, lastNonSpace + 1);
            else plainStr = "";
            
            cout << "Decrypted Plain Text: " << plainStr << endl;
        } else {
            break;
        }
    }

    return 0;
}
