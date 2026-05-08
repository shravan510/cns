import sys
from math import gcd
sys.stdout.reconfigure(encoding='utf-8')


def are_coprime(a, b):
    return gcd(a, b) == 1


def extended_gcd(a, b):
    if b == 0:
        return a, 1, 0
    g, x1, y1 = extended_gcd(b, a % b)
    return g, y1, x1 - (a // b) * y1


def mod_inverse(a, m):
    g, x, _ = extended_gcd(a % m, m)
    if g != 1:
        raise ValueError(f"Inverse doesn't exist for {a} mod {m}")
    return x % m


n = int(input("How many equations? "))

moduli = []
for i in range(n):
    m = int(input(f"Enter modulus m{i+1}: "))
    moduli.append(m)

remainders = []
for i in range(n):
    r = int(input(f"Enter remainder r{i+1} (x mod {moduli[i]} = ?): "))
    remainders.append(r)

print()
print("Checking if all moduli are pairwise coprime...")
all_good = True
for i in range(n):
    for j in range(i + 1, n):
        g = gcd(moduli[i], moduli[j])
        coprime = are_coprime(moduli[i], moduli[j])
        print(f"gcd({moduli[i]}, {moduli[j]}) = {g} -> {'coprime OK' if coprime else 'NOT coprime - ERROR!'}")
        if not coprime:
            all_good = False

if not all_good:
    print()
    print("Error: All moduli must be pairwise coprime for CRT to work!")
    exit()

print("All pairs are coprime -> OK")
print()

M = 1
for m in moduli:
    M *= m
print(f"M = product of all moduli = {M}")

print()
total = 0
for i in range(n):
    Mi = M // moduli[i]
    yi = mod_inverse(Mi, moduli[i])
    term = remainders[i] * Mi * yi
    print(f"i={i+1}:\nMi = {M}/{moduli[i]} = {Mi},\nyi = {Mi}^-1 mod {moduli[i]} = {yi},\nterm = {remainders[i]}*{Mi}*{yi} = {term}")
    total += term

x = total % M
print(f"Total = {total}")
print(f"x = {total} mod {M} = {x}")

print()
print("Verification:")
for i in range(n):
    print(f"  {x} mod {moduli[i]} = {x % moduli[i]} (expected {remainders[i]})")
