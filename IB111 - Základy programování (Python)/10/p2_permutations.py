from ib111 import week_10  # noqa


# Napište čistou funkci, která ze vstupního seznamu vytvoří seznam
# všech jeho permutací (tedy seznamů takových, že jsou tvořena
# stejnými hodnotami v libovolném pořadí). Výsledný seznam permutací
# nechť je uspořádán lexikograficky.

# Nápověda: řešení se znatelně zjednoduší, budete-li celou dobu
# pracovat se seřazenou verzí vstupního seznamu (seřazení je nakonec
# také jen permutace). Dobré řešení pak vytvoří každou permutaci
# pouze jednou a také je vytvoří rovnou ve správném pořadí.

def permutations(word: list[int]) -> list[list[int]]:
    return perm_rec(sorted(word), set(), set(), [], [])\
        if len(word) > 0 else [[]]


def perm_rec(word: list[int], control: set[int], pres: set[int],
             ans: list[list[int]], prev: list[int]) -> list[list[int]]:
    # very rough fix, I will not be proud of this
    # a solution checking whether a number has already generate on a spot
    # before would be more effective, but less readable

    # textbook implementation: list with possible values
    # which is being popped from
    for i, num in enumerate(word):
        cur = prev.copy()
        cur_set = pres.copy()
        if i not in pres:
            cur.append(num)
            cur_set.add(i)
            if (len(cur) == len(word) and
                    to_bin(cur) not in control):
                ans.append(cur)
                control.add(to_bin(cur))
            else:
                perm_rec(word, control, cur_set, ans, cur)
    return ans


def to_bin(my_list: list[int]) -> int:
    ans = 0
    for i, num in enumerate(my_list):
        ans += num * 2 ** (len(my_list) - 1 - i)
    return ans


def main() -> None:
    assert permutations([]) == [[]]
    assert permutations([1, 1]) == [[1, 1]]
    assert permutations([1, 2]) == [[1, 2], [2, 1]]
    assert permutations([3, 1, 2]) == [[1, 2, 3],
                                       [1, 3, 2],
                                       [2, 1, 3],
                                       [2, 3, 1],
                                       [3, 1, 2],
                                       [3, 2, 1]]
    todo = [1, 1, 3]
    result = permutations(todo)
    assert result == [[1, 1, 3], [1, 3, 1], [3, 1, 1]]


if __name__ == '__main__':
    main()
