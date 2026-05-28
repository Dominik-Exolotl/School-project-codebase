from ib111 import week_08  # noqa


# Implementujte čistou funkci ‹frequency_sort›, která podle
# frekvencí výskytu seřadí hodnoty v seznamu ‹values›. Hodnoty se
# stejnou frekvencí výskytu nechť jsou seřazeny vzestupně podle
# hodnoty samotné. Výsledný seznam bude obsahovat každou hodnotu
# právě jednou.

def frequency_sort(values: list[int]) -> list[int]:
    # O = n + n + n log n = n log n
    counts: dict[int, int] = {}
    for val in values:
        counts[val] = counts.get(val, 0) + 1

    matrix: list[list[int]] = []
    for key, val in counts.items():
        while val > len(matrix):
            matrix.append([])
        matrix[val - 1].append(key)

    ans: list[int] = []
    for i in range(len(matrix) - 1, -1, -1):
        ans.extend(sorted(matrix[i]))
    return ans


def main() -> None:
    assert frequency_sort([]) == []
    assert frequency_sort([1]) == [1]
    assert frequency_sort([1, 3, 2, 4]) == [1, 2, 3, 4]
    assert frequency_sort([5, 6, 2, 5, 3, 3, 6, 5, 5, 6, 5]) == [5, 6, 3, 2]
    assert frequency_sort([1, 1, 2, 2, 2, 3, 3, 3, 3, 3, 5, 5,
                           5, 4, 4, 4, 4, 4, 4]) == [4, 3, 2, 5, 1]
    records = [1, 2, 2, 2, 3, 3]
    assert frequency_sort(records) == [2, 3, 1]
    assert records == [1, 2, 2, 2, 3, 3]
    records = []
    for _ in range(214):
        records.extend([0, 1, 2, 3, 4, 5, 6])
    assert frequency_sort(records) == [0, 1, 2, 3, 4, 5, 6]


if __name__ == "__main__":
    main()
