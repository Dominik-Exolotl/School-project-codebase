#!/usr/bin/env python3

# Povolené knihovny: typing, math

from typing import List

# IB002 Domácí úloha 4
#
# Trojková (ternární) soustava je poziční číselná soustava o základu 3,
# která používá číslice 0, 1, 2. Tedy např. číslo 42 ve trojkové soustavě
# zapíšeme jako (1120)₃.
#
# Vaším úkolem bude implementovat funkci, která pro zadané parametry
# ‹length› a ‹total› vrátí vzestupně seřazený Pythonovský seznam všech
# kladných celých čísel, která mají ve trojkové soustavě právě ‹length›
# číslic a jejichž součet trojkových číslic je právě ‹total›. Přitom
# uvažujeme pouze zápis čísla bez zbytečných levostranných nul, tedy
# např. číslo 42 má ve trojkové soustavě právě čtyři číslice, ne více.
#
# Příklady:
# Pro vstup ‹length = 3› a ‹total = 5› bude výstupem seznam:
#   [17, 23, 25]
# ve trojkové soustavě bychom totiž tato čísla zapsali jako:
#   (122)₃, (212)₃, (221)₃
#
# Pro vstup ‹length = 4› a ‹total = 2› bude výstupem seznam:
#   [28, 30, 36, 54]
# ve trojkové soustavě bychom totiž tato čísla zapsali jako:
#   (1001)₃, (1010)₃, (1100)₃, (2000)₃
#
# Počty čísel splňujících zadanou podmínku se dají zapsat do takovéto
# tabulky:
#
#          │                    total
#   length │  1   2   3   4   5   6   7   8   9  10  11  ...
#   ───────┼────────────────────────────────────────────
#      1   │  1   1   0   0   0   0   0   0   0   0   0
#      2   │  1   2   2   1   0   0   0   0   0   0   0
#      3   │  1   3   5   5   3   1   0   0   0   0   0
#      4   │  1   4   9  13  13   9   4   1   0   0   0
#      5   │  1   5  14  26  35  35  26  14   5   1   0
#     ...
#
# Při podrobnějším zkoumání této tabulky si můžete všimnout jisté
# pravidelnosti; snadno pak dopočítáte další řádky. Hodnoty v tabulce
# jednak můžete využít pro částečnou kontrolu toho, že vaše řešení
# počítá správně, jednak budou hrát roli v časové složitosti řešení.
#
# Smyslem tohoto úkolu je procvičit si rekurzi. Vstupy v testech budou
# takové, aby rozumně použitá rekurze nenarazila na žádný limit.
#
# Kritickou částí tohoto úkolu je časová složitost řešení. Pro splnění
# požadavků je třeba si jednak dobře rozmyslet, ve kterých chvílích
# je vhodné rekurzi ukončit, jednak si dát pozor na to, co přesně
# děláte s Pythonovskými seznamy a jakou mají tyto operace složitost.
#
# Při analýze časové složitosti jako obvykle zanedbáváme přesnou složitost
# aritmetických operací s čísly, tj. považujeme ji za konstantní.
#
# Nezapomeňte, že si můžete definovat pomocné funkce. V tomto úkolu je
# to určitě velmi vhodné.


def ternary_sum_two(length: int, total: int) -> List[int]:
    """
    vstup: ‹length› – kladné celé číslo
           ‹total› – kladné celé číslo
    výstup: vzestupně seřazený seznam všech kladných celých čísel,
            která mají ve trojkové soustavě právě ‹length› číslic
            a součet jejichž trojkových číslic je právě ‹total›
    časová složitost: O(T(length, total) · length),
        kde T(length, total) je hodnota z tabulky naznačené výše
    """
    if total > length * 2:
        return []
    numbers: List[int] = []

    for number in ternary_sum_two_rec(length, total, [0]):
        if digit_sum(number) == total:
            numbers.append(number)
    return numbers


def ternary_sum_two_rec(length: int, total: int, numbers: List[int]) -> List[int]:
    if length == 0:
        return numbers
    numbers_two: List[int] = []
    for number in numbers:
        cur_digit_sum = digit_sum(number)
        for j in range(3):
            if (cur_digit_sum <= total + j and number * 3 + j != number):
                numbers_two.append(number * 3 + j)
    return (ternary_sum_two_rec(length - 1, total, numbers_two))



def ternary_sum(length: int, total: int) -> List[int]:
    if total > length * 2:
        return []
    numbers = (ternary_sum_rec(length, total, [0]))
    return numbers


def ternary_sum_rec(length: int, total: int, numbers: List[int]) -> List[int]:
    if length == 0:
        return numbers
    numbers_two: List[int] = []
    for i in range(3):
        call_numbers: List[int] = []
        if i <= total and total - i <= (length - 1) * 2:
            for number in numbers:
                if number * 3 + i != number:
                    call_numbers.append(number * 3 + i)
        if call_numbers != []:
            numbers_two.extend(ternary_sum_rec(length - 1, total - i, call_numbers))
    return numbers_two



def digit_sum(number: int) -> int:
    sum = 0
    while number > 0:
        sum += (number % 3)
        number //= 3
        if number < 3:
            sum += (number % 3)
            number = 0
    return sum

def to_ternary(number: int) -> int:
    sum, i = 0, 0
    while number > 0:
        sum += (number % 3) * 10 ** i
        number //= 3
        i += 1
        if number < 3:
            sum += (number % 3) * 10 ** i
            number = 0
    return sum

def main():
    print(ternary_sum(3, 5))
    print(ternary_sum(4, 2))
    print(ternary_sum(1, 3))
    print(ternary_sum(2, 3))
    print(ternary_sum(1, 1))
    print(ternary_sum(2, 15))
    # print([(number, to_ternary(number)) for number in ternary_sum(20, 5)])

    assert ternary_sum_two(3, 5) == ternary_sum(3, 5)
    assert ternary_sum_two(4, 2) == ternary_sum(4, 2)
    assert ternary_sum_two(1, 3) == ternary_sum(1, 3)
    assert ternary_sum_two(2, 3) == ternary_sum(2, 3)
    assert ternary_sum_two(1, 1) == ternary_sum(1, 1)
    assert ternary_sum_two(2, 15) == ternary_sum(2, 15)
    assert ternary_sum_two(20, 5) == ternary_sum(20,5)

if __name__ == '__main__':
    from time import time
    i = 15
    print(f"\nCall: ternary_sum({i}, {i})")
    start = time()
    res = ternary_sum(i, i)
    end = time()
    print(f"Time: {end - start} sec.")
    main()


