import sys
sys.stdout.reconfigure(encoding='utf-8')


def gcd(a, b):
    while b:
        print(f"gcd({a}, {b}) -> remainder = {a} % {b} = {a % b}")
        a, b = b, a % b
    return a


def extended_gcd(a, b):
    print(f"extended_gcd({a}, {b})")
    if b == 0:
        print(f"  base case: return gcd={a}, x=1, y=0")
        return a, 1, 0
    g, x1, y1 = extended_gcd(b, a % b)
    x = y1
    y = x1 - (a // b) * y1
    print(f"  back at extended_gcd({a}, {b}): g={g}, x1={x1}, y1={y1}")
    print(f"  x = y1 = {x}")
    print(f"  y = x1 - ({a}//{b})*y1 = {x1} - {a//b}*{y1} = {y}")
    return g, x, y


a = int(input("Enter first number: "))
b = int(input("Enter second number: "))

print()
print("--- Euclidean GCD ---")
result = gcd(a, b)
print(f"GCD({a}, {b}) = {result}")

print()
print("--- Extended Euclidean GCD ---")
g, x, y = extended_gcd(a, b)
print()
print(f"GCD = {g}")
print(f"x = {x}, y = {y}")
print(f"Verification: {a}*{x} + {b}*{y} = {a*x + b*y}")
