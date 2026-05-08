import sys
import struct
import random
sys.stdout.reconfigure(encoding='utf-8')


def rotl(x, n):
    return ((x << n) | (x >> (32 - n))) & 0xFFFFFFFF


def sha1_int(message):
    msg = message.encode('utf-8')
    orig_len = len(msg) * 8
    msg += b'\x80'
    while len(msg) % 64 != 56:
        msg += b'\x00'
    msg += struct.pack('>Q', orig_len)
    H = [0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0]
    for bi in range(len(msg) // 64):
        chunk = msg[bi*64:(bi+1)*64]
        W = [struct.unpack('>I', chunk[i*4:(i+1)*4])[0] for i in range(16)]
        for i in range(16, 80):
            W.append(rotl(W[i-3]^W[i-8]^W[i-14]^W[i-16], 1))
        a,b,c,d,e = H
        for i in range(80):
            if i < 20:   f,k = (b&c)|((~b)&d), 0x5A827999
            elif i < 40: f,k = b^c^d, 0x6ED9EBA1
            elif i < 60: f,k = (b&c)|(b&d)|(c&d), 0x8F1BBCDC
            else:        f,k = b^c^d, 0xCA62C1D6
            f &= 0xFFFFFFFF
            temp = (rotl(a,5)+f+e+k+W[i]) & 0xFFFFFFFF
            e,d,c,b,a = d,c,rotl(b,30),a,temp
        H = [(H[j] + v) & 0xFFFFFFFF for j,v in enumerate([a,b,c,d,e])]
    return (H[0]<<128)|(H[1]<<96)|(H[2]<<64)|(H[3]<<32)|H[4]


def extended_gcd(a, b):
    if b == 0:
        return a, 1, 0
    g, x1, y1 = extended_gcd(b, a % b)
    return g, y1, x1 - (a // b) * y1


def mod_inverse(a, m):
    g, x, _ = extended_gcd(a % m, m)
    if g != 1:
        raise ValueError("Inverse doesn't exist")
    return x % m


def is_prime(n):
    if n < 2: return False
    if n in (2,3,5,7): return True
    if n % 2 == 0: return False
    r, d = 0, n-1
    while d % 2 == 0: r+=1; d//=2
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if a >= n: continue
        x = pow(a, d, n)
        if x == 1 or x == n-1: continue
        for _ in range(r-1):
            x = pow(x, 2, n)
            if x == n-1: break
        else: return False
    return True


print("DSS - Digital Signature Standard")
print()

p = int(input("Enter p (large prime): "))
q = int(input("Enter q (prime divisor of p-1): "))
g = int(input("Enter g (generator, g^q mod p must = 1): "))

print()

if not is_prime(p):
    print(f"Error: p={p} is not prime!")
    exit()
print(f"p={p} is prime -> OK")

if not is_prime(q):
    print(f"Error: q={q} is not prime!")
    exit()
print(f"q={q} is prime -> OK")

if (p - 1) % q != 0:
    print(f"Error: q does not divide p-1!")
    exit()
print(f"q divides (p-1) -> OK")

if pow(g, q, p) != 1:
    print(f"Error: g^q mod p != 1, g is not a valid generator!")
    exit()
print(f"g^q mod p = {pow(g,q,p)} -> OK")

print()
x = random.randint(1, q - 1)
y = pow(g, x, p)
print(f"Private key x = {x}  (keep this secret!)")
print(f"Public key  y = g^x mod p = {g}^{x} mod {p} = {y}")

message = input("\nEnter message to sign: ").strip()
m_hash = sha1_int(message)
print(f"\nSHA-1 hash of message = {m_hash}")

k = random.randint(1, q - 1)
print(f"Random k = {k}")

r = pow(g, k, p) % q
print(f"r = (g^k mod p) mod q = {r}")

if r == 0:
    print("r is 0, pick different k!")
    exit()

k_inv = mod_inverse(k, q)
s = (k_inv * (m_hash + x * r)) % q
print(f"s = k_inv * (hash + x*r) mod q = {s}")

if s == 0:
    print("s is 0, pick different k!")
    exit()

print(f"\nSignature: (r={r}, s={s})")

print()
print("--- Verifying signature ---")
w = mod_inverse(s, q)
u1 = (m_hash * w) % q
u2 = (r * w) % q
v = (pow(g, u1, p) * pow(y, u2, p)) % p % q

print(f"w = s^-1 mod q = {w}")
print(f"u1 = hash*w mod q = {u1}")
print(f"u2 = r*w mod q = {u2}")
print(f"v = ((g^u1 * y^u2) mod p) mod q = {v}")
print()

if v == r:
    print("Signature is VALID (v == r)")
else:
    print("Signature is INVALID (v != r)")

print()
print("--- Now testing with tampered message ---")
tampered = message + " (hacked)"
m_hash2 = sha1_int(tampered)
w2 = mod_inverse(s, q)
u1_2 = (m_hash2 * w2) % q
u2_2 = (r * w2) % q
v2 = (pow(g, u1_2, p) * pow(y, u2_2, p)) % p % q
print(f"v = {v2}, r = {r}")
if v2 == r:
    print("Tampered message accepted (bad!)")
else:
    print("Tampered message rejected correctly!")
