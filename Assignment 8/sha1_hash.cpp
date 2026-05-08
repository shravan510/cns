#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>

using namespace std;

class SHA1 {
public:
    static string hash(const string &text) {
        SHA1 sha1;
        return sha1.process(text);
    }
private:
    unsigned int H[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
    unsigned int leftRotate(unsigned int v, unsigned int amt) {
        return (v << amt) | (v >> (32 - amt));
    }
    
    string process(const string &text) {
        vector<unsigned char> msg(text.begin(), text.end());
        unsigned long long bit_len = msg.size() * 8;
        
        msg.push_back(0x80);
        while ((msg.size() * 8) % 512 != 448) {
            msg.push_back(0x00);
        }
        
        for (int i = 7; i >= 0; --i) {
            msg.push_back((bit_len >> (i * 8)) & 0xFF);
        }
        
        for (size_t offset = 0; offset < msg.size(); offset += 64) {
            unsigned int w[80];
            for (int i = 0; i < 16; ++i) {
                w[i] = (msg[offset + i*4] << 24) | (msg[offset + i*4 + 1] << 16) | (msg[offset + i*4 + 2] << 8) | (msg[offset + i*4 + 3]);
            }
            for (int i = 16; i < 80; ++i) {
                w[i] = leftRotate(w[i-3] ^ w[i-8] ^ w[i-14] ^ w[i-16], 1);
            }
            
            unsigned int a = H[0];
            unsigned int b = H[1];
            unsigned int c = H[2];
            unsigned int d = H[3];
            unsigned int e = H[4];
            
            for (int i = 0; i < 80; ++i) {
                unsigned int f, k;
                if (i < 20) {
                    f = (b & c) | ((~b) & d);
                    k = 0x5A827999;
                } else if (i < 40) {
                    f = b ^ c ^ d;
                    k = 0x6ED9EBA1;
                } else if (i < 60) {
                    f = (b & c) | (b & d) | (c & d);
                    k = 0x8F1BBCDC;
                } else {
                    f = b ^ c ^ d;
                    k = 0xCA62C1D6;
                }
                
                unsigned int temp = leftRotate(a, 5) + f + e + k + w[i];
                e = d;
                d = c;
                c = leftRotate(b, 30);
                b = a;
                a = temp;
            }
            
            H[0] += a;
            H[1] += b;
            H[2] += c;
            H[3] += d;
            H[4] += e;
        }
        
        stringstream ss;
        for (int i = 0; i < 5; ++i) {
            ss << hex << setw(8) << setfill('0') << H[i];
        }
        return ss.str();
    }
};

int main() {
    cout << "SHA-1 Algorithm implementation\n";
    cout << "Enter the text to hash: ";
    string input_text;
    getline(cin, input_text);
    
    string hash_value = SHA1::hash(input_text);
    
    cout << "\nInput string: '" << input_text << "'\n";
    cout << "SHA-1 Hash: " << hash_value << endl;
    cout << "Hash length: " << hash_value.length() * 4 << " bits" << endl;
    
    return 0;
}
