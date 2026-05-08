import sys
sys.stdout.reconfigure(encoding='utf-8')


def caesar(text, shift, encrypt):
    text = text.upper().replace(" ", "")
    if not encrypt:
        shift = (26 - shift % 26) % 26
    else:
        shift = shift % 26

    result = ""
    for ch in text:
        if ch.isalpha():
            new_ch = chr((ord(ch) - ord('A') + shift) % 26 + ord('A'))
            print(f"{ch} -> {new_ch}")
            result += new_ch
        else:
            print(f"{ch} -> {ch}")
            result += ch
    return result


print("Caesar Cipher")
print("1. Encrypt")
print("2. Decrypt")
choice = input("Choice: ")
shift = int(input("Shift: "))
text = input("Text: ")

encrypt = (choice == "1")
print()
result = caesar(text, shift, encrypt)

print()
print("Input:", text.upper().replace(" ", ""))
print("Shift:", shift)
print("Result:", result)
