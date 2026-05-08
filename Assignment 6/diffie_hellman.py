import sys
sys.stdout.reconfigure(encoding='utf-8')

def is_prime(n):
    if n < 2:
        return False
    if n in (2, 3):
        return True
    if n % 2 == 0:
        return False
    r, d = 0, n - 1
    while d % 2 == 0:
        r += 1
        d //= 2
    for a in [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37]:
        if a >= n:
            continue
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        for _ in range(r - 1):
            x = pow(x, 2, n)
            if x == n - 1:
                break
        else:
            return False
    return True


p = int(input("Enter prime number p: "))
if not is_prime(p):
    print(f"Error: p = {p} is not a prime number!")
    exit()
print(f"p = {p} is prime -> OK")

g = int(input("Enter generator g (1 < g < p): "))
if not (1 < g < p):
    print(f"Error: g must be between 1 and p")
    exit()
print(f"g = {g} is in range -> OK")

a = int(input("Enter Alice's private key: "))
if not (1 <= a <= p - 2):
    print(f"Error: Alice's key must be in range [1, {p-2}]")
    exit()
print(f"Alice's private key = {a} -> OK")

b = int(input("Enter Bob's private key: "))
if not (1 <= b <= p - 2):
    print(f"Error: Bob's key must be in range [1, {p-2}]")
    exit()
print(f"Bob's private key = {b} -> OK")

print()
Ya = pow(g, a, p)
Yb = pow(g, b, p)
print(f"Alice's public key: Ya = {g}^{a} mod {p} = {Ya}")
print(f"Bob's public key:   Yb = {g}^{b} mod {p} = {Yb}")

print()
Ka = pow(Yb, a, p)
Kb = pow(Ya, b, p)
print(f"Alice's shared key: Ka = {Yb}^{a} mod {p} = {Ka}")
print(f"Bob's shared key:   Kb = {Ya}^{b} mod {p} = {Kb}")

print()
if Ka == Kb:
    print(f"Shared key matches! Ka = Kb = {Ka}")
else:
    print("Keys don't match - something went wrong!")
