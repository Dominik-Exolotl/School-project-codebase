#!/usr/bin/env python3

# Povolené knihovny: typing, math

from typing import List, Tuple

# IB002 Domácí úloha 3.
#
# Vaším úkolem bude implementovat dvě funkce s využitím principu binárního
# vyhledávání. V obou případech musí být časová složitost vašeho algoritmu
# nejvýše logaritmická, tedy být ve třídě O(log n).
#
# Dejte si dobrý pozor na složitosti operací s Pythonovskými seznamy.
# Nezapomeňte, že slicing s[x:y] vytváří kopii části seznamu a má tedy nutně
# časovou složitost lineární vůči velikosti vytvořené kopie.
#
# Obě zadané funkce musí být čisté, tj. nesmí modifikovat zadaný vstup.
#
# V tomto a dalších úkolech budeme používat pojem „pole“ pro zdůraznění
# skutečnosti, že se k Pythonovským seznamům chováme jako k polím,
# tj. zejména zde nevyužíváme jejich schopnosti se rozšiřovat a zkracovat.
#
# (Pythonovské seznamy jsou ve skutečnosti tzv. dynamická pole, což je
#  komplikovanější datová struktura, která si zachovává některé dobré
#  vlastnosti pole, např. konstantní přístup k libovolnému prvku.)


# Část 1.
# Implementujte funkci partition, která rozdělí zadané seřazené pole na tři
# části: část s prvky menšími než zadaný klíč, část s prvky rovnými zadanému
# klíči a část s prvky většími než zadaný klíč.
def partition(numbers: List[int], key: int) -> Tuple[int, int]:
    """
    vstup: ‹numbers› – seřazené pole celých čísel
           ‹key›     – celé číslo
    výstup: dvojice ‹left, right› splňující následující podmínky
        left a right jsou celá čísla v rozsahu od 0 do len(numbers) včetně
        prvky na indexech z intervalu [0, left) jsou menší než ‹key›
        prvky na indexech z intervalu [left, right) jsou rovné ‹key›
        prvky na indexech z intervalu [right, len(numbers)) jsou > ‹key›
        (zápis [a, b) znamená polouzavřený interval, tedy včetně a, ale bez b)
    časová složitost: O(log n), kde n je velikost vstupního pole

    Příklady:
    Pro vstup ([1, 3, 3, 7], 3) funkce vrátí dvojici (1, 3).
    Pro vstup ([1, 3, 3, 7, 17, 42, 69, 420], 11) funkce vrátí dvojici (4, 4).
    """
    bottom, top = 0, len(numbers) - 1 if numbers != [] else 0
    if numbers != [] and numbers[top] < key:
        return (top + 1, top + 1)
    elif numbers == [] or numbers[bottom] > key:
        return (0, 0)
    while bottom != top:
        middle = (bottom + top) // 2
        if numbers[middle] < key:
            bottom = middle + 1
        else:
            top = middle
    lower = bottom
    bottom, top = 0, len(numbers) - 1 if numbers != [] else 0
    while bottom != top:
        middle = (bottom + top) // 2
        if numbers[middle + 1] <= key:
            bottom = middle + 1
        else:
            top = middle
    higher = top
    return (lower, higher + 1)


# Část 2.
# Implementujte funkci minimum, která najde minimální hodnotu v poli
# různých čísel s jediným lokálním minimem.
def minimum(numbers: List[int]) -> int:
    """
    vstup: ‹numbers› – pole vzájemně různých čísel, které obsahuje
                       právě jedno lokální minimum
           lokální minimum definujeme jako prvek pole takový,
           že je menší než jeho sousední prvky (má-li nějaké;
           lokální minimum může být i na kraji pole)
    výstup: hodnota minimálního prvku
    časová složitost: O(log n), kde n je velikost vstupního pole

    Příklady:
    Pro vstup [10, 8, 6, 4, 2, 1, 3, 5, 7, 9] funkce vrátí číslo 1.
    Pro vstup [0, 1, 2, 3, 4, 5, 6, 7, 8, 9] funkce vrátí číslo 0.
    """
    bottom, top = 0, len(numbers) - 1
    while bottom != top:
        middle = (bottom + top) // 2
        if middle != top and numbers[middle + 1] <= numbers[middle]:
            bottom = middle + 1
        elif middle != bottom and numbers[middle - 1] <= numbers[middle]:
            top = middle - 1
        else:
            return numbers[middle]
    return numbers[bottom]


"""
def main():
    print(partition([1, 3, 3, 7], 0))
    print(partition([1, 3, 3, 7], 3))
    print(partition([1,1,1,1,1,1], 1))
    print(partition([1,1,1,1,1,1], 3))
    print(partition([4,4,4,4,4,4], 3))
    print(partition([0], 0))
    print(partition([], 0))
    print(partition([1, 3, 3, 7, 17, 42, 69, 420], 11))
    print(partition([1, 3, 3, 3, 3, 42, 69, 420], 11))
    print(partition([1, 7, 7, 7, 17, 42, 69, 420], 3))
    print(partition([1, 7, 7, 7, 17, 42, 69, 420], 7))
    print(partition([1, 3, 3, 7, 17, 42, 69, 420], 1))

    print(minimum([10, 8, 6, 4, 2, 1, 3, 5, 7, 9]))
    print(minimum([0, 1, 2, 3, 4, 5, 6, 7, 8, 9]))
    print(minimum([12, 1, 2, 3, 4, 5, 6, 7, 8, 9]))
    print(minimum([10, 9, 2, 3, 4, 5, 6, 7, 8, 9]))
    print(minimum([10, 1, 2, 3, 4, 5, 6, 7, 8, 9]))
    print(minimum([10, 1, 2, 3, 4, 5, 6, 7, 8, 9]))
    print(minimum([10, 8, 6, 5, 4, 5, 6, 7, 8, 9]))
    print(minimum([10, 9, 3, 4, 5, 6, 7, 8, 9]))
    print(minimum([19, 18, 17, 16, 15, 14, 0, 10, 11, 12, 13]))
    print(minimum([0]))
    print(minimum([19, 18, 17, 16, 15, 14, 0, 10, 11, 12, 13]))


if __name__ == '__main__':
    main()
"""
