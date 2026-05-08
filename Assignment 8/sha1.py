import sys
import struct
sys.stdout.reconfigure(encoding='utf-8')


def rotl(x, n):
    return ((x << n) | (x >> (32 - n))) & 0xFFFFFFFF


def sha1(message):
    msg = message.encode('utf-8')
    original_len = len(msg) * 8

    msg += b'\x80'
    while len(msg) % 64 != 56:
        msg += b'\x00'
    msg += struct.pack('>Q', original_len)

    print(f"Original message: '{message}'")
    print(f"After padding: {len(msg)} bytes ({len(msg) // 64} block(s))")

    H0 = 0x67452301
    H1 = 0xEFCDAB89
    H2 = 0x98BADCFE
    H3 = 0x10325476
    H4 = 0xC3D2E1F0

    for block_i in range(len(msg) // 64):
        chunk = msg[block_i*64:(block_i+1)*64]
        W = [struct.unpack('>I', chunk[i*4:(i+1)*4])[0] for i in range(16)]
        for i in range(16, 80):
            W.append(rotl(W[i-3] ^ W[i-8] ^ W[i-14] ^ W[i-16], 1))

        a, b, c, d, e = H0, H1, H2, H3, H4

        for i in range(80):
            if i < 20:
                f = (b & c) | ((~b) & d)
                k = 0x5A827999
            elif i < 40:
                f = b ^ c ^ d
                k = 0x6ED9EBA1
            elif i < 60:
                f = (b & c) | (b & d) | (c & d)
                k = 0x8F1BBCDC
            else:
                f = b ^ c ^ d
                k = 0xCA62C1D6

            f &= 0xFFFFFFFF
            temp = (rotl(a, 5) + f + e + k + W[i]) & 0xFFFFFFFF
            e, d, c, b, a = d, c, rotl(b, 30), a, temp

        H0 = (H0 + a) & 0xFFFFFFFF
        H1 = (H1 + b) & 0xFFFFFFFF
        H2 = (H2 + c) & 0xFFFFFFFF
        H3 = (H3 + d) & 0xFFFFFFFF
        H4 = (H4 + e) & 0xFFFFFFFF

        print(f"Block {block_i+1} done -> H0={H0:08X} H1={H1:08X} H2={H2:08X} H3={H3:08X} H4={H4:08X}")

    return f"{H0:08X}{H1:08X}{H2:08X}{H3:08X}{H4:08X}"


text = input("Enter text to hash: ")
print()
result = sha1(text)
print()
print("SHA-1 Hash:", result)
