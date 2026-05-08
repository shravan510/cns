import sys
sys.stdout.reconfigure(encoding='utf-8')

PC1 = [57,49,41,33,25,17,9,1,58,50,42,34,26,18,10,2,59,51,43,35,27,19,11,3,60,52,44,36,63,55,47,39,31,23,15,7,62,54,46,38,30,22,14,6,61,53,45,37,29,21,13,5,28,20,12,4]
PC2 = [14,17,11,24,1,5,3,28,15,6,21,10,23,19,12,4,26,8,16,7,27,20,13,2,41,52,31,37,47,55,30,40,51,45,33,48,44,49,39,56,34,53,46,42,50,36,29,32]
LEFT_SHIFTS = [1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1]
IP = [58,50,42,34,26,18,10,2,60,52,44,36,28,20,12,4,62,54,46,38,30,22,14,6,64,56,48,40,32,24,16,8,57,49,41,33,25,17,9,1,59,51,43,35,27,19,11,3,61,53,45,37,29,21,13,5,63,55,47,39,31,23,15,7]
IP_INV = [40,8,48,16,56,24,64,32,39,7,47,15,55,23,63,31,38,6,46,14,54,22,62,30,37,5,45,13,53,21,61,29,36,4,44,12,52,20,60,28,35,3,43,11,51,19,59,27,34,2,42,10,50,18,58,26,33,1,41,9,49,17,57,25]
E = [32,1,2,3,4,5,4,5,6,7,8,9,8,9,10,11,12,13,12,13,14,15,16,17,16,17,18,19,20,21,20,21,22,23,24,25,24,25,26,27,28,29,28,29,30,31,32,1]
P = [16,7,20,21,29,12,28,17,1,15,23,26,5,18,31,10,2,8,24,14,32,27,3,9,19,13,30,6,22,11,4,25]
S = [
    [[14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7],[0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8],[4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0],[15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13]],
    [[15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10],[3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5],[0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15],[13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9]],
    [[10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8],[13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1],[13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7],[1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12]],
    [[7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15],[13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9],[10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4],[3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14]],
    [[2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9],[14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6],[4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14],[11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3]],
    [[12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11],[10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8],[9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6],[4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13]],
    [[4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1],[13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6],[1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2],[6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12]],
    [[13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7],[1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2],[7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8],[2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11]]
]


def permute(block, table):
    return [block[i - 1] for i in table]

def left_shift(bits, n):
    return bits[n:] + bits[:n]

def xor(a, b):
    return [x ^ y for x, y in zip(a, b)]

def text_to_bits(text):
    bits = []
    for ch in text:
        v = ord(ch)
        for i in range(7, -1, -1):
            bits.append((v >> i) & 1)
    return bits

def hex_to_bits(h):
    bits = []
    for ch in h.upper():
        v = int(ch, 16)
        for i in range(3, -1, -1):
            bits.append((v >> i) & 1)
    return bits

def bits_to_hex(bits):
    result = ""
    for i in range(0, len(bits), 4):
        val = int("".join(str(b) for b in bits[i:i+4]), 2)
        result += format(val, 'X')
    return result

def bits_to_text(bits):
    result = ""
    for i in range(0, len(bits), 8):
        val = int("".join(str(b) for b in bits[i:i+8]), 2)
        result += chr(val)
    return result


def generate_keys(key_bits):
    key56 = permute(key_bits, PC1)
    C, D = key56[:28], key56[28:]
    keys = []
    for i in range(16):
        C = left_shift(C, LEFT_SHIFTS[i])
        D = left_shift(D, LEFT_SHIFTS[i])
        rk = permute(C + D, PC2)
        keys.append(rk)
        print(f"Round {i+1} key: {''.join(str(b) for b in rk)}")
    return keys


def feistel(R, rk):
    expanded = permute(R, E)
    xored = xor(expanded, rk)
    out = []
    for i in range(8):
        chunk = xored[i*6:(i+1)*6]
        row = (chunk[0] << 1) | chunk[5]
        col = (chunk[1] << 3) | (chunk[2] << 2) | (chunk[3] << 1) | chunk[4]
        val = S[i][row][col]
        for k in range(3, -1, -1):
            out.append((val >> k) & 1)
    return permute(out, P)


def des_block(block, keys, decrypt):
    ip_out = permute(block, IP)
    L, R = ip_out[:32], ip_out[32:]
    order = list(reversed(keys)) if decrypt else keys
    for i in range(16):
        F = feistel(R, order[i])
        new_R = xor(L, F)
        L, R = R, new_R
        print(f"Round {i+1:2d}: L = {''.join(str(b) for b in L)}  R = {''.join(str(b) for b in R)}")
    combined = R + L
    return permute(combined, IP_INV)


key_str = input("Enter Key (max 8 chars): ").strip()
key_str = key_str[:8].ljust(8, '0')
key_bits = text_to_bits(key_str)

print()
print("Generating 16 round keys...")
round_keys = generate_keys(key_bits)

while True:
    print()
    print("1. Encrypt  2. Decrypt  3. Exit")
    choice = input("Choice: ").strip()

    if choice == "1":
        plain = input("Plaintext: ").strip()
        while len(plain) % 8 != 0:
            plain += ' '
        plain_bits = text_to_bits(plain)
        cipher_bits = []
        print()
        for i in range(len(plain_bits) // 64):
            block = plain_bits[i*64:(i+1)*64]
            print(f"--- Block {i+1} ---")
            cipher_bits += des_block(block, round_keys, False)
        print("Encrypted (HEX):", bits_to_hex(cipher_bits))

    elif choice == "2":
        hex_in = input("Ciphertext (HEX): ").strip()
        cipher_bits = hex_to_bits(hex_in)
        plain_bits = []
        print()
        for i in range(len(cipher_bits) // 64):
            block = cipher_bits[i*64:(i+1)*64]
            print(f"--- Block {i+1} ---")
            plain_bits += des_block(block, round_keys, True)
        print("Decrypted:", bits_to_text(plain_bits).rstrip())

    elif choice == "3":
        break
