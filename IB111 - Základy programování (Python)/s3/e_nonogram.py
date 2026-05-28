from ib111 import week_10  # noqa

# «Malované křížovky¹» (nonogramy) jsou logické hlavolamy, u kterých je cílem
# vybarvit některá políčka čtvercové sítě podle zadané číselné legendy.
# Výsledkem je typicky jednoduchý obrázek. Existují různé druhy malovaných
# křížovek, v této úloze nás budou zajímat pouze ty základní černobílé.
#
# ¹ ‹https://en.wikipedia.org/wiki/Nonogram›
#
# Zadání malované křížovky vypadá např. takto:
#  ┌──────────────────────────────┐
#  │               1              │
#  │               2     1  1     │
#  │         1  2  1  4  2  1  3  │
#  │       ┌──┬──┬──┬──┬──┬──┬──┐ │
#  │     1 │  │  │  │  │  │  │  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │ 1 1 1 │  │  │  │  │  │  │  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │     7 │  │  │  │  │  │  │  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │   2 1 │  │  │  │  │  │  │  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │     3 │  │  │  │  │  │  │  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │   1 1 │  │  │  │  │  │  │  │ │
#  │       └──┴──┴──┴──┴──┴──┴──┘ │
#  └──────────────────────────────●
#
# Číselná legenda u řádků a sloupců ukazuje, kolik políček máme v dané řadě
# (řádku nebo sloupci) vybarvit a jak mají být vybarvená políčka seskupena.
# Pokud bychom tedy například měli legendu «1 3 2» a řádek délky 9 políček,
# pak jej můžeme vyplnit jedním z těchto způsobů:
#
#  ┌──┬──┬──┬──┬──┬──┬──┬──┬──┐
#  │▓▓│  │▓▓│▓▓│▓▓│  │▓▓│▓▓│  │
#  └──┴──┴──┴──┴──┴──┴──┴──┴──┘
#  ┌──┬──┬──┬──┬──┬──┬──┬──┬──┐
#  │▓▓│  │▓▓│▓▓│▓▓│  │  │▓▓│▓▓│
#  └──┴──┴──┴──┴──┴──┴──┴──┴──┘
#  ┌──┬──┬──┬──┬──┬──┬──┬──┬──┐
#  │▓▓│  │  │▓▓│▓▓│▓▓│  │▓▓│▓▓│
#  └──┴──┴──┴──┴──┴──┴──┴──┴──┘
#
# Řešením malované křížovky je vybarvení políček takové, že každý řádek
# a každý sloupec odpovídá zadané legendě. Výše uvedený příklad má tedy
# následující (jediné) řešení:
#  ┌──────────────────────────────┐
#  │               1              │
#  │               2     1  1     │
#  │         1  2  1  4  2  1  3  │
#  │       ┌──┬──┬──┬──┬──┬──┬──┐ │
#  │     1 │  │  │▓▓│  │  │  │  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │ 1 1 1 │  │▓▓│  │▓▓│  │  │▓▓│ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │     7 │▓▓│▓▓│▓▓│▓▓│▓▓│▓▓│▓▓│ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │   2 1 │  │  │▓▓│▓▓│  │  │▓▓│ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │     3 │  │  │  │▓▓│▓▓│▓▓│  │ │
#  │       ├──┼──┼──┼──┼──┼──┼──┤ │
#  │   1 1 │  │  │▓▓│  │▓▓│  │  │ │
#  │       └──┴──┴──┴──┴──┴──┴──┘ │
#  └──────────────────────────────●
#
# V této úloze si zkusíte napsat program, který bude schopen některé jednodušší
# malované křížovky řešit pomocí techniky backtrackingu. Jednotlivá políčka
# křížovky budeme reprezentovat typem ‹Pixel›, což je zde typový alias pro
# ‹int› použitý pouze pro lepší čitelnost anotací.

Pixel = int
EMPTY, FULL, UNKNOWN = 0, 1, 2

# Máme zde připravené globální konstanty ‹EMPTY› (reprezentuje prázdné
# políčko), ‹FULL› (reprezentuje vybarvené políčko), ‹UNKNOWN› (reprezentuje
# neznámý stav políčka). Počet různých druhů políček si můžete pro účely
# implementace případně rozšířit, ale tyto tři konstanty zachovejte.
#
# Dále máme připraven typový alias pro číselnou legendu. Legenda pro řádky bude
# v seznamu uložená zleva doprava, legenda pro sloupce shora dolů.

Clue = list[int]


# Nakonec je připravena třída ‹Picture›, která bude reprezentovat výsledný
# obrázek. Tuto třídu můžete libovolně upravovat (přidávat vlastní atributy
# a metody), ale zachovejte parametry metody ‹__init__› i způsob inicializace
# atributů ‹height›, ‹width› a ‹pixels›.

class Picture:
    def __init__(self, height: int, width: int):
        self.height = height
        self.width = width
        self.pixels = [[UNKNOWN for _ in range(width)]
                       for _ in range(height)]


# Nejprve implementujte čistou funkci ‹gen_lines_with_prefix›, která vrátí
# seznam všech řad délky ‹size›, které odpovídají zadané legendě (‹clue›)
# a zároveň začínají zadaným prefixem (‹prefix›). Předpokládejte, že ‹prefix›
# má délku nejvýše ‹size› a obsahuje pouze hodnoty ‹EMPTY› a ‹FULL›.
# Na pořadí seznamů uvnitř vnějšího seznamu nezáleží.
#
# «Nápověda:» Využijte backtracking. Zkuste začít implementací pro situace,
# kdy je ‹prefix› prázdný, a tuto implementaci pak rozšiřte.

#     # So a couple things need to be changed:
#     # Current issue is max recursion depth and prefix filled with unknown
#     # The solution could be using multiple cycles in the recursive version
#     #       that would of course mean saving the changes into a list, which
#     #       would be used to reverse them after a recursive call
#     # The conditions would be as follows:
#     #   prefix[idx] != UNKNOWN -> do the check logic (as is right bellow)
#     #   prefix[idx - 1] == FULL (valid...) and clue[-1] > 0 (valid...)
#     #       -> continue filling with FULLs
#     #   prefix[idx - 1] == FULL (valid...) and clue[-1] == 0 (valid...)
#     #       -> add a single EMPTY
#     #       -> pottentialy end the cycle and do recursive calls
#     #   prefix[idx - 1] == EMPTY (valid...)
#     #       -> start filling with FULLs
#     # These conditions are executed within some sort of a while cycle,
#     # which would end when a recursion would need to be called
#     #   -> recursion would be called for prefixes filled with all
#     #      possible EMPTY amounts.
def gen_lines_with_prefix(clue: Clue, size: int, prefix: list[Pixel]
                          ) -> list[list[Pixel]]:
    clue.copy()
    clue.reverse()
    retval = gen_lines_with_prefix_rec(clue, 0, prefix + [UNKNOWN for _ in range(size - len(prefix))])
    print(retval)
    return retval


def gen_lines_with_prefix_rec(clue: Clue, idx: int, prefix: list[Pixel]
                              ) -> list[list[Pixel]]:
    ans: list[list[Pixel]] = []
    initial = idx

    if idx >= len(prefix):
        if len(clue) == 0 or (len(clue) == 1 and clue[-1] == 0):
            return [prefix.copy()]
        else:
            return ans

    last_empty = False
    changes: list[Pixel] = []
    while idx < len(prefix):
        # value from prefix
        # if EMPTY is appended through this, incorrect number of recursions
        # will be called
        if prefix[idx] != UNKNOWN:
            changes.append(prefix[idx])
            if prefix[idx] == EMPTY:
                last_empty = True
                if len(clue) > 0 and clue[-1] == 0:
                    clue.pop()
            else:
                if len(clue) > 0 and clue[-1] == 0 or len(clue) == 0:
                    return ans
                clue[-1] -= 1
            idx += 1
        # previous pixel was filled before the function call
        elif last_empty and len(prefix) > 0 and prefix[idx - 1] == EMPTY or idx == 0:
            break
        # clue is empty -> the rest has to be filled with EMPTY
        elif len(clue) == 0:
            changes.append(EMPTY)
            idx += 1
        # clue was started or is forced by an EMPTY
        else:
            amnt = clue.pop()
            changes.extend([FULL for _ in range(amnt)])
            changes.append(EMPTY)
            idx += amnt + 2
            break

    print("1:", prefix, changes, clue, idx)

    # do the changes
    for i in range(initial, idx - 1):
        prefix[i], changes[i - initial] = changes[i - initial], prefix[i]

    print("2:", prefix, changes, clue, idx)

    # end reached in cycle
    if idx >= len(prefix):
        retval = gen_lines_with_prefix_rec(clue, idx, prefix)
        for i in range(initial, idx - 1):
            prefix[i] = changes[i - initial]
            if prefix[i] == FULL:
                if i <= 0 or i > 0 and prefix[i - 1] == EMPTY:
                    clue.append(1)
                else:
                    clue[-1] += 1
        return retval

    print("3:", prefix, changes, clue, idx)
    print(idx, len(prefix), sum([num + 1 for num in clue if num > 0]))
    for i in range(idx - 1, len(prefix) - sum([num + 1 for num in clue if num > 0]) + 2):
        print(i)
        if i == -1:
            prefix[0] == FULL
            retval = gen_lines_with_prefix_rec(clue, 1, prefix)
            ans.extend(retval)
            prefix[0] = UNKNOWN
        if i > 0:
            retval = gen_lines_with_prefix_rec(clue, i, prefix)
            ans.extend(retval)
        if prefix[i] != UNKNOWN:
            break
        changes.append(prefix[i])
        prefix[i] = EMPTY
        idx += 1

    print("4:", prefix, changes, clue, idx)

    # revert the changes
    for i in range(initial, idx - 1):
        prefix[i] = changes[i - initial]
        if prefix[i] == FULL:
            if i <= 0 or i > 0 and prefix[i - 1] == EMPTY:
                clue.append(1)
            else:
                clue[-1] += 1

    print("5:", prefix, changes, clue, idx)

    return ans


# Dále implementujte čistou funkci ‹solve›, která najde řešení malované
# křížovky se zadanou legendou. Pokud žádné řešení neexistuje, vrátí ‹None›.
# Pokud existuje více než jedno řešení, vrátí libovolné z nich.
#
# «Nápověda:» Využijte backtracking. Použijte funkci ‹gen_lines_with_prefix›.
# Začněte v levém horním rohu. Střídejte řádky a sloupce. V testech budeme
# používat jen takové vstupy, které se tímto přístupem dají dostatečně rychle
# vyřešit.


def solve(rows: list[Clue], cols: list[Clue]) -> Picture | None:
    # useful help functions and rules:
    # middle - count all other clues with gaps, if the area within is less
    #       than half of the middle clue: fill from the middle
    # from edge - if one filled is given and the closest clue to it
    #       is bordering the edge, fill clue - (edge to mid) blocks
    # clue done - if the clue is biggest or other rules certifyingle set
    #       it's position, we can check if it's completed and create emptys
    #       on adjacent pixels
    # from edge neg - if a clue has defined position and is lowest / greatest,
    #       all pixels except fillable ones are marked EMPTY
    # fill - if the lowest / highest clue cannot or has to fit
    #       into a confined space, it is filled accordingly
    # It would be enough to implement those for special cases, but these
    # are the rules I use when solving those and I don't need to quess.

    cur_bfs: list[list[list[int]]] = [[[UNKNOWN for _ in range(len(cols))]
                                       for _ in range(len(rows))]]
    for (_, idx, is_row) in pick_best(rows, cols):
        next_bfs: list[list[list[int]]] = []
        while len(cur_bfs) > 0:
            cur = cur_bfs.pop()
            if is_row:
                next_poss = gen_lines_with_prefix(
                    rows[idx], len(cols), cur[idx])
            else:
                next_poss = gen_lines_with_prefix(
                    cols[idx], len(rows), [row[idx] for row in cur])
            if next_poss == []:
                continue
            for possible in next_poss:
                next = [row.copy() for row in cur]
                if is_row:
                    next[idx] = possible
                else:
                    for j, pixel in enumerate(possible):
                        next[j][idx] = pixel
                next_bfs.append(next)
        cur_bfs = next_bfs

    ans = None
    if len(cur_bfs) > 0:
        ans = Picture(len(rows), len(cols))
        ans.pixels = cur_bfs[0]
    return ans


def pick_best(rows: list[Clue], cols: list[Clue]) -> list[tuple[bool, int]]:
    ans = ([(sum([clue + 1 for clue in row]) - 1, i, True)
           for i, row in enumerate(rows)] + 
           [(sum([clue + 1 for clue in col]) - 1, i, False)
           for i, col in enumerate(cols)])
    ans.sort()
    ans.reverse()
    return ans


# def middle(clues: Clue, size: int, cur: list[Pixel]) -> bool:
#     left = 0
#     started = -1
#     for i in range(size):


def main() -> None:
    # print("Long line:")
    # print(len(gen_lines_with_prefix([1, 1, 99995], 100000, [])))
    # --- empty prefix ---

    assert sorted(gen_lines_with_prefix([1, 3, 2], 9, [])) == [
        [0, 1, 0, 1, 1, 1, 0, 1, 1],
        [1, 0, 0, 1, 1, 1, 0, 1, 1],
        [1, 0, 1, 1, 1, 0, 0, 1, 1],
        [1, 0, 1, 1, 1, 0, 1, 1, 0],
    ]

    assert sorted(gen_lines_with_prefix([1], 4, [])) == [
        [0, 0, 0, 1],
        [0, 0, 1, 0],
        [0, 1, 0, 0],
        [1, 0, 0, 0],
    ]

    assert gen_lines_with_prefix([], 10, []) \
        == [[0, 0, 0, 0, 0, 0, 0, 0, 0, 0]]

    assert gen_lines_with_prefix([1, 1, 1, 1], 6, []) == []

    assert gen_lines_with_prefix([1, 1, 1, 1], 7, []) \
        == [[1, 0, 1, 0, 1, 0, 1]]

    assert gen_lines_with_prefix([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 64, []) \
        == [[1, 0, 1, 1, 0, 1, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 0,
             1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0,
             1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0,
             1, 1, 1, 1, 1, 1, 1, 1, 1, 1]]

    assert len(gen_lines_with_prefix([1, 2, 3, 4, 5, 6, 7, 8, 9, 10], 67,
                                     [])) == 286

    # --- non-empty prefix ---

    assert sorted(gen_lines_with_prefix([1, 3, 2], 9, [1, 0, 1])) == [
        [1, 0, 1, 1, 1, 0, 0, 1, 1],
        [1, 0, 1, 1, 1, 0, 1, 1, 0],
    ]

    assert sorted(gen_lines_with_prefix([1], 4, [0])) == [
        [0, 0, 0, 1],
        [0, 0, 1, 0],
        [0, 1, 0, 0],
    ]

    assert gen_lines_with_prefix([], 10, [0, 0, 0]) \
        == [[0, 0, 0, 0, 0, 0, 0, 0, 0, 0]]

    assert gen_lines_with_prefix([1, 1, 1, 1], 7, [0]) == []

    assert gen_lines_with_prefix([1, 2, 3, 4, 5, 6, 7, 8, 9, 10],
                                 1000, [1, 1]) == []

    assert len(gen_lines_with_prefix([1, 2, 3, 4, 5, 6, 7, 8, 9, 10],
                                     100,
                                     [0 for _ in range(32)])) == 1001

    # --- solve ---

    pic = solve([[1], [1, 1, 1], [7], [2, 1], [3], [1, 1]],
                [[1], [2], [1, 2, 1], [4], [1, 2], [1, 1], [3]])

    assert pic is not None
    assert pic.width == 7
    assert pic.height == 6
    assert pic.pixels == [
        [0, 0, 1, 0, 0, 0, 0],
        [0, 1, 0, 1, 0, 0, 1],
        [1, 1, 1, 1, 1, 1, 1],
        [0, 0, 1, 1, 0, 0, 1],
        [0, 0, 0, 1, 1, 1, 0],
        [0, 0, 1, 0, 1, 0, 0],
    ]

    assert solve([[2], [], [2]], [[1, 1], [2]]) is None

    pic = solve([[2], [], [2]], [[1, 1], [1, 1]])
    assert pic is not None
    assert pic.width == 2
    assert pic.height == 3
    assert pic.pixels == [[1, 1], [0, 0], [1, 1]]

    solve([[]], [[], [], []])

    print(solve([[1]], [[], [], [1]]).pixels)


if __name__ == '__main__':
    main()
