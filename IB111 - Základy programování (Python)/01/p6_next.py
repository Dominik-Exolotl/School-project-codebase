from ib111 import week_01  # noqa
from math import trunc


# Napište funkci, která pro zadané číslo ‹number› najde nejbližší větší
# číslo, které je násobkem čísla ‹k›.

def next_multiple(number, k):
    dif = k - (number % k)
    return number + dif


# Dále napište funkci, která pro zadané číslo ‹number› najde
# nejbližší větší prvočíslo.


def next_prime(number):
    i = number + 1 if number > 1 else 2
    while not is_prime(i):
        i += 1
    return i


def is_prime(i):
    for j in range(2, trunc(i ** 0.5) + 1):
        if i % j == 0:
            return False
    return True


def main():
    assert next_multiple(1, 2) == 2
    assert next_multiple(10, 7) == 14
    assert next_multiple(10, 5) == 15
    assert next_multiple(54, 6) == 60
    assert next_multiple(131, 29) == 145
    assert next_multiple(123, 112) == 224
    assert next_multiple(423, 90) == 450

    assert next_prime(1) == 2
    assert next_prime(2) == 3
    assert next_prime(3) == 5
    assert next_prime(4) == 5
    assert next_prime(11) == 13
    assert next_prime(12) == 13
    assert next_prime(13) == 17


if __name__ == "__main__":
    main()
