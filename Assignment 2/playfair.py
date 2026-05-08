import sys
sys.stdout.reconfigure(encoding='utf-8')


def build_matrix(key):
    key = key.upper().replace("J", "I")
    seen = set("J")
    chars = []
    for ch in key:
        if ch.isalpha() and ch not in seen:
            seen.add(ch)
            chars.append(ch)
    for ch in "ABCDEFGHIKLMNOPQRSTUVWXYZ":
        if ch not in seen:
            seen.add(ch)
            chars.append(ch)
    return [chars[i*5:(i+1)*5] for i in range(5)]


def find_pos(matrix, ch):
    if ch == 'J':
        ch = 'I'
    for r in range(5):
        for c in range(5):
            if matrix[r][c] == ch:
                return r, c


def prepare(text):
    text = "".join(('I' if c == 'J' else c) for c in text.upper() if c.isalpha())
    result = ""
    i = 0
    while i < len(text):
        result += text[i]
        if i + 1 < len(text):
            if text[i] == text[i+1]:
                result += 'X'
            else:
                result += text[i+1]
                i += 1
        i += 1
    if len(result) % 2 != 0:
        result += 'X'
    return result


def playfair(text, key, encrypt):
    matrix = build_matrix(key)
    d = 1 if encrypt else -1

    if encrypt:
        text = prepare(text)
    else:
        text = "".join(c for c in text.upper() if c.isalpha())
        if len(text) % 2 != 0:
            text += 'X'

    print()
    print("Playfair Matrix:")
    for row in matrix:
        print(" ".join(row))
    print()
    print("Prepared text:", text)
    print("Digrams:", " ".join(text[i:i+2] for i in range(0, len(text), 2)))
    print()

    result = ""
    for i in range(0, len(text), 2):
        a, b = text[i], text[i+1]
        r1, c1 = find_pos(matrix, a)
        r2, c2 = find_pos(matrix, b)

        if r1 == r2:
            enc_a = matrix[r1][(c1 + d) % 5]
            enc_b = matrix[r2][(c2 + d) % 5]
            rule = "same row"
        elif c1 == c2:
            enc_a = matrix[(r1 + d) % 5][c1]
            enc_b = matrix[(r2 + d) % 5][c2]
            rule = "same col"
        else:
            enc_a = matrix[r1][c2]
            enc_b = matrix[r2][c1]
            rule = "rectangle"

        print(f"Pair ({a},{b}) -> [{rule}] -> ({enc_a},{enc_b})")
        result += enc_a + enc_b

    return result


print("Playfair Cipher")
print("1. Encrypt")
print("2. Decrypt")
choice = input("Choice: ")
key = input("Key: ")
text = input("Text: ")

result = playfair(text, key, choice == "1")
print()
print("Result:", result)
