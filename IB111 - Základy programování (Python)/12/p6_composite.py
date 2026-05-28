from ib111 import week_12  # noqa
from math import floor


# Napište čistou funkci ‹highly_composite›, která dostane na vstupu
# množinu přirozených čísel a vrátí množinu těch z nich, která jsou
# vysoce složená relativně k původní množině. Přirozené číslo je
# vysoce složené, má-li striktně víc dělitelů (a to včetně těch,
# které v zadané množině nejsou), než libovolné menší číslo ze
# zadané množiny.

def highly_composite(numbers: set[int]) -> set[int]:
    max_div_num = 0
    ans = set()
    for num in sorted(numbers):
        factoriz = factorization(num)
        num_of_div = 1
        for _, val in factoriz.items():
            num_of_div *= (val + 1)
        if num_of_div > max_div_num:
            max_div_num = num_of_div
            ans.add(num)
    return ans


def factorization(num: int) -> dict[int, int]:
    ans: dict[int, int] = {}
    for i in range(2, floor(num ** 0.5) + 1):
        while num % i == 0:
            ans[i] = ans.get(i, 0) + 1
            num //= i
        if num <= 1:
            break
    if num > 1:
        ans[num] = 1
    return ans


def main() -> None:
    small_c = {1, 2, 4, 6, 12, 24, 36, 48}

    assert highly_composite({1, 3, 7, 12}) == {1, 3, 12}
    assert highly_composite(set(range(1, 50))) == small_c

    big1 = set(range(1, 100)) | big_set(6, 4)
    big2 = set(range(1, 1000)) | big_set(6, 8)
    big1_c = {60, big_n(4, 2), big_n(5, 2), big_n(4, 3), big_n(5, 3)}
    big2_c = {60, 120, 180, 240, 360, 720, 840,
              big_n(5, 5), big_n(5, 6), big_n(5, 7)}
    assert highly_composite(big1) == small_c | big1_c
    assert highly_composite(big2) == small_c | big2_c


def big_set(a: int, b: int) -> set[int]:
    return set([big_n(i, j)
                for i in range(1, a)
                for j in range(b)])


def big_n(i: int, j: int) -> int:
    return 7 ** i * 10099 ** j


if __name__ == '__main__':
    main()
