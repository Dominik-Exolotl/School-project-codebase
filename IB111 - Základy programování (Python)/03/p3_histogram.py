from ib111 import week_03  # noqa


# Napište (čistou) funkci, která pro zadaný seznam nezáporných čísel
# ‹data› vrátí nový seznam obsahující dvojice – číslo a jeho
# četnost. Výstupní seznam musí být seřazený vzestupně dle první
# složky. Můžete předpokládat, že v ‹data› se nachází pouze celá
# čísla z rozsahu [0, 100] (včetně).

def histogram(data):
    """
    ans = []
    for num1 in data:
        mark = False
        for i in range(len(ans)):
            num2, count = ans[i]
            if num1 == num2:
                ans[i] = (num2, count + 1)
                mark = True
            break
        if not mark:
            ans.append((num1, 1))
    ans = sort(ans)
    return ans
    # O(n^2 + n * log n) = O(2n^2) = O(n^2)
    """
    lowest = None
    last = None
    summed = 0
    ans = []
    while summed < len(data):
        for num1 in data:
            if (lowest is None or num1 < lowest) and\
                    (last is None or num1 > last):
                lowest = num1
        count = count_occur(lowest, data)
        ans.append((lowest, count))
        summed += count
        last = lowest
        lowest = None
    # O(n*2n) = O(n^2)
    return ans


def count_occur(num, data):
    ans = 0
    for num2 in data:
        if num2 == num:
            ans += 1
    return ans


def main() -> None:
    assert histogram([1, 2, 3, 2, 1]) == [(1, 2), (2, 2), (3, 1)]
    assert histogram([7, 1, 7, 1, 5]) == [(1, 2), (5, 1), (7, 2)]
    assert histogram([1, 1, 1]) == [(1, 3)]
    assert histogram([]) == []


if __name__ == "__main__":
    main()
