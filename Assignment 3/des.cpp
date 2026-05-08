#include <bits/stdc++.h>
using namespace std;

string round_keys[16];
string plainText;

string left_shift_one(string key){
    string new_key = "";

    for (int i = 1; i < 28; i++)
    {
        new_key += key[i];
    }
    new_key += key[0];
    return new_key;
}

string left_shift_two(string key){
    string new_key = "";
    for(int i=0;i<2;i++){
        for (int j = 1; j < 28; j++){
            new_key += key[j];
        }
        new_key += key[0];
        key=new_key;
        new_key="";
    }
    return key;
}

void generate_keys(string key)
{
    int pc1[56] = {
        57, 49, 41, 33, 25, 17, 9,
        1, 58, 50, 42, 34, 26, 18,
        10, 2, 59, 51, 43, 35, 27,
        19, 11, 3, 60, 52, 44, 36,
        63, 55, 47, 39, 31, 23, 15,
        7, 62, 54, 46, 38, 30, 22,
        14, 6, 61, 53, 45, 37, 29,
        21, 13, 5, 28, 20, 12, 4
    };

    int pc2[48] = {
        14, 17, 11, 24, 1,  5,  3,  28,
        15, 6,  21, 10, 23, 19, 12, 4,
        26, 8,  16, 7,  27, 20, 13, 2,
        41, 52, 31, 37, 47, 55, 30, 40,
        51, 45, 33, 48, 44, 49, 39, 56,
        34, 53, 46, 42, 50, 36, 29, 32
    };

    string pc1_key="";

    for(int i=0;i<56;i++){
        pc1_key+=key[pc1[i]-1];
    }

    string left=pc1_key.substr(0,28);
    string right=pc1_key.substr(28,28);

    for(int i=0;i<16;i++){
        if(i==0||i==1||i==8||i==15){
            left=left_shift_one(left);
            right=left_shift_one(right);
        }else{
            left=left_shift_two(left);
            right=left_shift_two(right);
        }

        string combined_key=left+right;
        string round_key="";
        for(int i=0;i<48;i++){
            round_key+=combined_key[pc2[i]-1];
        }
        round_keys[i]=round_key;
        cout<<"Round "<<i+1<<" Key: "<<round_keys[i]<<endl;
    }
}

string XOR(string a,string b){
    string res="";
    int n=b.size();

    for(int i=0;i<n;i++){
        if(a[i]!=b[i]){
            res+='1';
        }else{
            res+='0';
        }
    }
    return res;
}

string convertDecimalToBinary(int decimal){
	string binary;
    while(decimal != 0) {
		binary = (decimal % 2 == 0 ? "0" : "1") + binary; 
		decimal = decimal/2;
	}
	while(binary.length() < 4){
		binary = "0" + binary;
	}
    return binary;
}

int convertBinaryToDecimal(string binary){
    int decimal = 0;
	int counter = 0;
	int size = binary.length();
	for(int i = size-1; i >= 0; i--)
	{
    	if(binary[i] == '1'){
        	decimal += pow(2, counter);
    	}
    counter++;
	}
	return decimal;
}




string stringToBinary(string s) {
    string bin = "";
    for(int i=0; i<s.length(); i++) {
        char c = s[i];
        string charBin = convertDecimalToBinary((unsigned char)c);
        while(charBin.length() < 8) charBin = "0" + charBin;
        bin += charBin;
    }
    return bin;
}

string binaryToString(string bin) {
    string s = "";
    for(int i = 0; i < bin.length(); i += 8) {
        string byte = bin.substr(i, 8);
        char c = (char)convertBinaryToDecimal(byte);
        s += c;
    }
    return s;
}

string binaryToHex(string bin) {
    string hexStr = "";
    for(int i = 0; i < bin.length(); i += 4) {
        int val = convertBinaryToDecimal(bin.substr(i, 4));
        if(val < 10) hexStr += (char)('0' + val);
        else hexStr += (char)('A' + val - 10);
    }
    return hexStr;
}

string hexToBinary(string hexStr) {
    string bin = "";
    for(int i=0; i<hexStr.length(); i++) {
        char c = hexStr[i];
        int val = 0;
        if(c >= '0' && c <= '9') val = c - '0';
        else if(c >= 'A' && c <= 'F') val = c - 'A' + 10;
        else if(c >= 'a' && c <= 'f') val = c - 'a' + 10;
        
        string charBin = convertDecimalToBinary(val);
        while(charBin.length() < 4) charBin = "0" + charBin;
        bin += charBin;
    }
    return bin;
}

string encrypt(string plain, bool isDecrypt){
    int IP_TB[64] = {
        58, 50, 42, 34, 26, 18, 10, 2,
        60, 52, 44, 36, 28, 20, 12, 4,
        62, 54, 46, 38, 30, 22, 14, 6,
        64, 56, 48, 40, 32, 24, 16, 8,
        57, 49, 41, 33, 25, 17, 9, 1,
        59, 51, 43, 35, 27, 19, 11, 3,
        61, 53, 45, 37, 29, 21, 13, 5,
        63, 55, 47, 39, 31, 23, 15, 7
    };

    int EX_TB[48] = { 
	32,1,2,3,4,5,4,5, 
	6,7,8,9,8,9,10,11, 
	12,13,12,13,14,15,16,17, 
	16,17,18,19,20,21,20,21, 
	22,23,24,25,24,25,26,27, 
	28,29,28,29,30,31,32,1 
	}; 
	
	int SB_TB[8][4][16]=  {{ 
        14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7, 
        0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8, 
        4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0, 
        15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13 
    }, 
    { 
        15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10, 
        3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5, 
        0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15, 
        13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9 
    }, 
    { 
        10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8, 
        13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1, 
        13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7, 
        1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12 
    }, 
    { 
        7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15, 
        13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9, 
        10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4, 
        3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14 
    }, 
    { 
        2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9, 
        14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6, 
        4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14, 
        11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3 
    }, 
    { 
        12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11, 
        10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8, 
        9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6, 
        4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13 
    }, 
    { 
        4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1, 
        13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6, 
        1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2, 
        6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12 
    }, 
    { 
        13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7, 
        1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2, 
        7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8, 
        2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11 
    }};
	
	int PM_TB[32] = { 
	16,7,20,21,29,12,28,17, 
	1,15,23,26,5,18,31,10, 
	2,8,24,14,32,27,3,9,
	19,13,30,6,22,11,4,25 
	}; 
	
	int INV_PM[64]= { 
	40,8,48,16,56,24,64,32, 
	39,7,47,15,55,23,63,31, 
	38,6,46,14,54,22,62,30, 
	37,5,45,13,53,21,61,29, 
	36,4,44,12,52,20,60,28, 
	35,3,43,11,51,19,59,27, 
	34,2,42,10,50,18,58,26, 
	33,1,41,9,49,17,57,25 
	};
    
    string perm_key="";
    for(int i=0;i<64;i++){
        perm_key+=plain[IP_TB[i]-1];
    }

    string left=perm_key.substr(0,32);
    string right=perm_key.substr(32,32);


    for(int i=0;i<16;i++){
        int key_index = isDecrypt ? 15 - i : i;
        string expand="";
        for(int j=0;j<48;j++){
            expand+=right[EX_TB[j]-1];
        }

        string xored=XOR(round_keys[key_index],expand);
        string res="";


        for(int i=0;i<8; i++){ 
			// Finding row and column indices to lookup the
			// substituition box
      		string row1= xored.substr(i*6,1) + xored.substr(i*6 + 5,1);
      		int row = convertBinaryToDecimal(row1);
      		string col1 = xored.substr(i*6 + 1,1) + xored.substr(i*6 + 2,1) + xored.substr(i*6 + 3,1) + xored.substr(i*6 + 4,1);;
			int col = convertBinaryToDecimal(col1);
			int val = SB_TB[i][row][col];
			res += convertDecimalToBinary(val);  
		} 

        string perm2="";

        for(int i=0;i<32;i++){
            perm2+=res[PM_TB[i]-1];
        }
        xored=XOR(perm2,left);

        left = xored; 
		if(i < 15){ 
			string temp = right;
			right = xored;
			left = temp;
		}

    }

    string com_text=left+right;
    string cipherText="";
    for(int i=0;i<64;i++){
        cipherText+=com_text[INV_PM[i]-1];
    }
    return cipherText;

}

int main()
{
    string keyStr;
    cout << "Enter Key (up to 8 characters for 64-bit): ";
    getline(cin, keyStr);
    
    // pad key with zeros to 8 chars if needed, or take first 8 chars
    while(keyStr.length() < 8) keyStr += '0'; 
    if(keyStr.length() > 8) keyStr = keyStr.substr(0, 8);
    
    string keyBin = stringToBinary(keyStr);
    generate_keys(keyBin);

    while(true) {
        int choice;
        cout << "\n1. Encrypt\n2. Decrypt\n3. Exit\nEnter choice: ";
        if (!(cin >> choice)) break;
        cin.ignore();

        if (choice == 1) {
            string plainStr;
            cout << "Enter Plain Text: ";
            getline(cin, plainStr);
            // Pad to multiple of 8
            while (plainStr.length() % 8 != 0) plainStr += ' ';

            string plainBin = stringToBinary(plainStr);
            string cipherBin = "";
            for (int i = 0; i < plainBin.length(); i += 64) {
                cipherBin += encrypt(plainBin.substr(i, 64), false);
            }
            string cipherHex = binaryToHex(cipherBin);
            
            // The raw string output also exists if special characters are desired as per request
            string cipherStr = binaryToString(cipherBin);
            cout << "Encrypted Cipher Text (Hex): " << cipherHex << endl;
            // cout << "Encrypted Cipher Text (Raw): " << cipherStr << endl;

        } else if (choice == 2) {
            string cipherHex;
            cout << "Enter Cipher Text : ";
            getline(cin, cipherHex);
            
            string cipherBin = hexToBinary(cipherHex);
            string plainBin = "";
            for (int i = 0; i < cipherBin.length(); i += 64) {
                plainBin += encrypt(cipherBin.substr(i, 64), true);
            }
            string plainStr = binaryToString(plainBin);
            
            // Clean padding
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