from ib111 import week_10  # noqa
from math import sqrt, trunc


# Napište predikát, který rozhodne, zda lze dané číslo ‹num› napsat
# jako součet ⟦∑ᵢ₌₁ⁿaᵢ²⟧, kde ⟦n⟧ je zadáno parametrem ‹count› a
# ⟦aᵢ⟧ jsou po dvou různá kladná čísla. Jinými slovy, lze ‹num›
# zapsat jako součet ‹count› druhých mocnin různých kladných čísel?

def is_sum_of_squares(num: int, count: int) -> bool:
    return is_sum_of_squares_rec(0, 0, num, count)


def is_sum_of_squares_rec(summ: int, last: int, num: int, count: int) -> bool:
    if summ == num and count == 0:
        return True
    if count > 0 and summ <= num:
        for i in range(trunc(sqrt(num)) + 1, last, -1):
            # pointlessly goes through a lot of big numbers
            # that are definitely out of the range of possibility
            if is_sum_of_squares_rec(summ + i ** 2, i, num, count - 1):
                return True
    return False


def main() -> None:
    assert is_sum_of_squares(42, 3)
    assert not is_sum_of_squares(42, 2)
    assert not is_sum_of_squares(18, 2)
    assert not is_sum_of_squares(100, 3)
    assert is_sum_of_squares(100, 5)
    assert not is_sum_of_squares(1000, 13)
    assert is_sum_of_squares(1, 1)


if __name__ == '__main__':
    main()
