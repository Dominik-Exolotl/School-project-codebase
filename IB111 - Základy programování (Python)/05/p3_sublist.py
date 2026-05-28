from ib111 import week_05  # noqa


# V tomto příkladu dostanete dva seznamy obsahující celá čísla.
# Vaším úkolem je napsat čistou funkci ‹largest_common_sublist_sum›,
# která najde takový společný podseznam seznamů ‹left› a ‹right›,
# který má největší celkový součet, a tento součet vrátí.

# Podseznamem seznamu ‹S› myslíme takový seznam ‹T›, pro který
# existuje číslo ‹k› takové, že platí ‹S[k + i] == T[i]› pro všechna
# ‹i› taková, že ⟦0 ≤ i < len(T)⟧. Například seznam ‹[1, 2]› je
# podseznamem seznamu ‹[0, 1, 2, 3]›, kde ‹k = 1›.

# Složitost může být v nejhorším případě až kubická vzhledem k délce
# delšího vstupního seznamu.

def largest_common_sublist_sum(left: list[int], right: list[int]) -> int:
    maximum = 0
    for i in range(len(left)):
        if i < 0:
            continue
        j = 0
        while j < len(right):
            sublist_sum = 0
            i2, j2 = i, j
            k = None  # index behind negative element
            while i2 < len(left) and j2 < len(right) and left[i2] == right[j2]:
                if left[i2] < 0 and k is None:
                    if sublist_sum > maximum:
                        maximum = sublist_sum
                    k = j2 + 1
                sublist_sum += left[i2]
                i2 += 1
                j2 += 1
            if sublist_sum > maximum:
                maximum = sublist_sum
            j = k if k is not None else (j2 if j2 != j else j + 1)
    return maximum


def main() -> None:
    l1: list[int] = []
    l2 = [1, 2, 3, 4, 5]
    l3 = [2, 3, 4, 6, 7, 9, 10]
    l4 = [1, 2, 3, 8, 9]

    assert largest_common_sublist_sum(l1, l2) == 0
    assert largest_common_sublist_sum(l2, l3) == 9
    assert largest_common_sublist_sum(l2, l4) == 6
    assert largest_common_sublist_sum(l3, l4) == 9
    left = [1, -1]
    right = [1, -1]
    assert largest_common_sublist_sum(left, right) == 1
    # assert(largest_common_sublist_sum(
    #     [1,1,1,1,1,-1,-1,-1,1,1,-1,1,1,1,1,1,1,1],
    #     [1,1,1,1,1,-1,-1,-1,1,1,-1,1,1,1,1,1,1,1])
    #        ) == 10
    # assert(largest_common_sublist_sum([1,1,1,1,1,-1,-1,-1,1,1,-1,1,1,1,1,1,1,1],
    #                                   [1,1,-1,1,1,1,1,1,1,1])
    #        ) == 8
    # assert(largest_common_sublist_sum([1,1,1,1,1,-1,-1,-1,1,-1,-1,1,1,1,1,1,1,1],
    #                                   [1,-1,-1,1,1,1,1,1,1,1])
    #        ) == 7


if __name__ == "__main__":
    main()
