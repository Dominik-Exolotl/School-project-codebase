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

# def gen_lines_with_prefix(clue: Clue, size: int, prefix: list[Pixel]
#                           ) -> list[list[Pixel]]:
#     clue = [clue[i] for i in range(len(clue) - 1, -1, -1)]  # copy + reverse
#     prefix = prefix + [UNKNOWN for _ in range(size - len(prefix))]
#     ans: list[tuple[int, list[Pixel], Clue]] = [(-1, [], clue)]
#     for i in range(size):
#         cur_ans = []
#         for cur_pos, cur, cur_clue in list(ans):
#             if sum([num + 1 for num in cur_clue if num > 0]) - 1 > size - i:
#                 continue
#             if cur_pos >= 0:
#                 to_append = FULL if cur_clue[-1] > 0 else EMPTY
#                 if prefix[i] != UNKNOWN and prefix[i] != to_append:
#                     return []  # conditions cannot be met with prefix
#             else:
#                 to_append = prefix[i]
#             if to_append in {EMPTY, UNKNOWN}:
#                 if cur_pos != -1 and cur_clue[-1] == 0:
#                     cur_clue.pop()
#                 if sum([num + 1 for num in cur_clue if num > 0]) <= size - i:
#                     cur_ans.append((-1, cur + [EMPTY], cur_clue))
#             if to_append in {FULL, UNKNOWN} and len(cur_clue) > 0:
#                 clue_copy = cur_clue.copy()
#                 clue_copy[-1] -= 1
#                 cur_ans.append((len(cur_clue) - 1, cur + [FULL], clue_copy))
#         ans = cur_ans
#     return [solution for _, solution, _ in ans]


def gen_lines_with_prefix(clue: Clue, size: int, prefix: list[Pixel]
                          ) -> list[list[Pixel]]:
    prefix = prefix + [UNKNOWN for _ in range(size - len(prefix))]
    clue.reverse()
    retval = gen_lines_with_prefix_rec(clue, size, prefix)
    clue.reverse()
    return retval


def gen_lines_with_prefix_rec(clue: Clue, size: int, prefix: list[Pixel]
                              ) -> list[list[Pixel]]:
    ans: list[list[Pixel]] = []

    if size == 0 and (len(clue) == 0 or clue[0] == 0):
        return [prefix.copy()]

    to_append = (EMPTY
                 if size < len(prefix) and prefix[-size - 1] == FULL
                 else prefix[-size])
    if (prefix[-size] != UNKNOWN and prefix[-size] != to_append or
            sum([num + 1 for num in clue if num > 0]) - 1 > size):
        return []  # conditions cannot be met with prefix

    if to_append in {EMPTY, UNKNOWN}:
        prefix[-size] = EMPTY
        ans.extend(gen_lines_with_prefix_rec(clue, size - 1, prefix))
        prefix[-size] = UNKNOWN

    if to_append in {FULL, UNKNOWN} and len(clue) > 0:
        ans.extend(append_full(clue, size, prefix))

    return ans


def append_full(clue: Clue, size: int, prefix: list[Pixel]
                ) -> list[list[Pixel]]:
    retval: list[list[Pixel]] = []
    get_back, is_ok = clue.pop(), True
    segment_copy: list[int] = []

    for i in range(get_back):
        segment_copy.append(prefix[-size + i])
        if prefix[-size + i] == EMPTY:
            is_ok = False
        prefix[-size + i] = FULL

    if is_ok:
        retval = gen_lines_with_prefix_rec(clue, size - get_back, prefix)

    for i in range(get_back):
        prefix[-size + i] = segment_copy[i]
    clue.append(get_back)

    return retval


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
    for i in range(min(len(rows), len(cols)) * 2):
        next_bfs: list[list[list[int]]] = []
        while len(cur_bfs) > 0:
            cur = cur_bfs.pop()
            if i % 2 == 0:
                next_poss = gen_lines_with_prefix(
                    rows[i // 2], len(cols), cur[i // 2])
            else:
                next_poss = gen_lines_with_prefix(
                    cols[i // 2], len(rows), [row[i // 2] for row in cur])
            if next_poss == []:
                continue
            for possible in next_poss:
                next = [row.copy() for row in cur]
                if i % 2 == 1:
                    for j, pixel in enumerate(possible):
                        next[j][i // 2] = pixel
                else:
                    next[i // 2] = possible
                next_bfs.append(next)
        cur_bfs = next_bfs

    ans = None
    if len(cur_bfs) > 0:
        ans = Picture(len(rows), len(cols))
        ans.pixels = cur_bfs[0]
    return ans


# def middle(clues: Clue, size: int, cur: list[Pixel]) -> bool:
#     left = 0
#     started = -1
#     for i in range(size):


def main() -> None:
    print("Long line:")
    print(len(gen_lines_with_prefix([1, 1, 99995], 100000, [])))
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


if __name__ == '__main__':
    main()
