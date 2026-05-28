from ib111 import week_10  # noqa


# «Slovní aritmetika¹» (někdy též cryptarithm nebo algebrogram) je matematický
# hlavolam zadaný jako rovnice se slovy, např. „SEND + MORE = MONEY“.
# Cílem je přiřadit každému písmenu unikátní² číslici tak, aby po jejich
# nahrazení rovnost platila. Přitom zápis žádného z čísel nesmí začínat nulou.
# V tomto konkrétním případě (a v desítkové soustavě) je jediné možné
# řešení, a to S → 9, E → 5, N → 6, D → 7, M → 1, O → 0, R → 8, Y → 2.
# Po tomto nahrazení číslicemi skutečně platí ⟦9567 + 1085 = 10652⟧.
#
# ¹ ‹https://en.wikipedia.org/wiki/Verbal_arithmetic›
# ² „Unikátní“ znamená, že dvě různá písmena nemohou mít přiřazenu stejnou
#   číslici.
#
# Cílem této úlohy je napsat čistou funkci, která podobné hlavolamy řeší,
# a to v zadané poziční soustavě (základem bude vždy celé číslo mezi 2 a 26
# včetně). Rovnice na vstupu je zadána dvěma parametry. Levá strana rovnice
# ‹lhs› je seznam (alespoň dvou) slov, přičemž každé slovo je dáno jako seznam
# písmen (jednoznakových řetězců). Pravá strana rovnice je pak je vždy právě
# jedno slovo (seznam písmen).
#
# Funkce vrátí slovník, který každému písmenu hlavolamu přiřazuje unikátní
# hodnotu číslice. Pokud existuje více řešení, funkce vrátí libovolné
# z nich. Pokud neexistuje žádné řešení, funkce vrátí ‹None›.
#
# Nápověda: Použijte techniku backtrackingu. Vzpomeňte si na svá
# základoškolská léta – zejména na sčítání pod sebou, které začíná vždy
# zprava. I zde se k řešení hodí postupně zkoušet přiřazovat hodnoty
# číslicím, které jsou u jednotlivých sčítanců co nejvíce vpravo, a rekurzi
# včas ukončit, když už je jasné, že výsledku není možno dosáhnout.


Word = list[str]
Solution = dict[str, int]


def solve(lhs: list[list[str]], rhs: list[str], base: int) \
        -> dict[str, int] | None:

    # remove immediately unsolvable equations
    max_left_len = max([len(word) for word in lhs])
    if max_left_len > len(rhs):
        return None

    return solve_rec(lhs, rhs, base, set([i for i in range(base)]),
                     {"": 0}, 0, -1)


def solve_rec(lhs: list[Word], rhs: Word, base: int,
              available: set[int], solution: Solution,
              carry: int, cur: int) -> Solution | None:
    # generate pottential variations for each column of the equation,
    # going from the last to first
    first_zeroes = [1 for word in lhs if solution.get(word[0], 1) == 0]
    if len(first_zeroes) > 0 or solution.get(rhs[0], 1) == 0:
        return None

    # if the first column has been reached, check the equality and return
    if cur < -len(rhs):
        left = sum([solution[word[cur]] for word in lhs if cur >= -len(word)])
        right = solution[rhs[0]] if cur == -len(rhs) else 0
        solution.pop("")  # "" used for short words
        return solution if left + carry == right else None

    # generate the chars in the current column
    chars = [word[cur] if -len(word) <= cur else "" for word in lhs]
    chars.append(rhs[cur])

    # add every variation to the solution and try to continue with it
    for sum_, variation in variations(available, len(lhs), carry % base,
                                      rhs[cur], base, chars, [], solution):
        cur_sol, cur_avail = unite(solution, available, variation)
        pottential = solve_rec(lhs, rhs, base, cur_avail, cur_sol,
                               sum_ // base + carry // base, cur - 1)
        if pottential is not None:
            return pottential
    return None


def unite(solution: Solution, available: set[int],
          variation: Solution) -> tuple[Solution, set[int]]:
    # add items from variation into the solution whilst removing them
    # from the available

    cur_sol = solution.copy()
    cur_avail = available.copy()

    for key, val in variation.items():
        if key not in cur_sol:
            cur_sol[key] = val
            cur_avail.remove(val)

    return cur_sol, cur_avail


def variations(avail: set[int], length: int, sum_: int, right: str,
               base: int, chars: list[str],
               ans: list[tuple[int, Solution]], part: Solution
               ) -> list[tuple[int, Solution]]:
    # generate variations, taking the already solved chars from the partial
    # solution in part, which also includes the "" key for words
    # that have already stopped

    if length == -1:
        if (sum_ - part[right]) % base == part[right]:
            ans.append((sum_ - part[right], part))
        return ans

    # cycle through remaining digits or the digit previously solved
    go_through = [part[chars[length]]] if chars[length] in part else avail
    for num in go_through:
        cur, cur_set = unite(part, avail, {chars[length]: num})
        variations(cur_set, length - 1, sum_ + num, right,
                   base, chars, ans, cur)

    return ans


def main() -> None:
    # SEND + MORE = MONEY
    assert solve([['S', 'E', 'N', 'D'],
                  ['M', 'O', 'R', 'E']],
                 ['M', 'O', 'N', 'E', 'Y'], 10) \
        == {'S': 9, 'E': 5, 'N': 6, 'D': 7, 'M': 1, 'O': 0, 'R': 8, 'Y': 2}

    for base in range(2, 27):
        # XY + XY = YX
        result = solve([['X', 'Y'], ['X', 'Y']], ['Y', 'X'], base)
        if base == 2 or base % 3 != 2:
            assert result is None
        else:
            x = base // 3
            y = 2 * x + 1
            assert result == {'X': x, 'Y': y}

    print(solve([['S', 'E', 'N', 'D'],
                 ['M', 'O', 'R', 'E']],
                ['C', 'A', 'S', 'H'], 16))
    print(solve([['X'], ['X'], ['X'], ['X']], ['X', 'Y', 'Y'], 2))
    print(solve([['M', 'O', 'N', 'E', 'Y'],
                 ['I', 'S']],
                ['C', 'A', 'S', 'H'], 16))

    print(solve([['A'], ['A'], ['A'], ['A'], ['A'], ['A']],
                ['R', 'G', 'H'], 4))

    test = [['S', 'O'],
            ['M', 'A', 'N', 'Y'],
            ['M', 'O', 'R', 'E'],
            ['M', 'E', 'N'],
            ['S', 'E', 'E', 'M'],
            ['T', 'O'],
            ['S', 'A', 'Y'],
            ['T', 'H', 'A', 'T'],
            ['T', 'H', 'E', 'Y'],
            ['M', 'A', 'Y'],
            ['S', 'O', 'O', 'N'],
            ['T', 'R', 'Y'],
            ['T', 'O'],
            ['S', 'T', 'A', 'Y'],
            ['A', 'T'],
            ['H', 'O', 'M', 'E'],
            ['S', 'O'],
            ['A', 'S'],
            ['T', 'O'],
            ['S', 'E', 'E'],
            ['O', 'R'],
            ['H', 'E', 'A', 'R'],
            ['T', 'H', 'E'],
            ['S', 'A', 'M', 'E'],
            ['O', 'N', 'E'],
            ['M', 'A', 'N'],
            ['T', 'R', 'Y'],
            ['T', 'O'],
            ['M', 'E', 'E', 'T'],
            ['T', 'H', 'E'],
            ['T', 'E', 'A', 'M'],
            ['O', 'N'],
            ['T', 'H', 'E'],
            ['M', 'O', 'O', 'N'],
            ['A', 'S'],
            ['H', 'E'],
            ['H', 'A', 'S'],
            ['A', 'T'],
            ['T', 'H', 'E'],
            ['O', 'T', 'H', 'E', 'R'],
            ['T', 'E', 'N']]

    output = ['T', 'E', 'S', 'T', 'S']
    retval = solve(test, output, 10)
    print(retval)
    assert retval is not None


if __name__ == '__main__':
    main()
