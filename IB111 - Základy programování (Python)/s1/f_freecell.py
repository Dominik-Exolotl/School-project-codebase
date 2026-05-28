from ib111 import week_03  # noqa


# «FreeCell¹» je pasiánsová karetní hra, kterou možná znáte jako součást
# operačních systémů jisté společnosti se sídlem v Redmondu. Ve hře se používá
# klasický balíček 52 karet se čtyřmi barvami (suits) a třinácti hodnotami
# (ranks) od esa po krále. Hrací pole obsahuje:
#
# • volná pole (cells) – typicky čtyři, ve variantách jedno až deset,
# • domácí pole (foundations) – vždy přesně čtyři, do každého z nich se
#   odkládají karty ve stejné barvě, postupně od esa po krále,
# • sloupce (cascades) – typicky osm, ve variantách čtyři až deset;
#   do sloupců se na začátku rozdají všechny karty.
#
# ¹ ‹https://en.wikipedia.org/wiki/FreeCell›
#
# Povolené přesuny karet jsou následující:
#
# • je možno přesouvat karty z volných polí a spodní karty sloupců;
# • na prázdné volné pole a do prázdného sloupce je možno položit libovolnou
#   kartu;
# • na prázdné domácí pole je možno položit eso libovolné barvy;
# • na kartu v domácím poli je možno položit kartu stejné barvy s hodnotou
#   přesně o jednu vyšší;
# • na spodní kartu sloupce je možno položit další kartu, pokud je její
#   hodnota přesně o jednu nižší a pokud se její barva liší (ve smyslu
#   červená / černá).
#
# Karty budeme reprezentovat jako dvojice ‹(rank, suit)›, kde rank je
# jedno z čísel 1 až 13 (pro karty s hodnotami 1, 11, 12, 13 máme níže
# zavedeny konstanty) a suit je jedno z čísel 0 až 3 (postupně reprezentující
# srdce, kára, piky a kříže; níže opět reprezentované konstantami).
# Zde uvedené konstanty nijak neměňte.

ACE, JACK, QUEEN, KING = 1, 11, 12, 13
HEARTS, DIAMONDS, CLUBS, SPADES = 0, 1, 2, 3


# Implementujte predikát ‹can_move›, tj. jestli je v zadané situaci možné
# provést přesun nějaké karty. Situace je reprezentována třemi seznamy,
# jejichž prvky jsou buď karty nebo ‹None›.
#
# • ‹cascades› je seznam spodních karet sloupců (‹None› je prázdný sloupec),
# • ‹cells› je seznam karet na volných polích (‹None› je prázdné pole),
# • ‹foundation› je seznam horních karet na domácích polích (‹None› je opět
#   prázdné pole).
#
# Předpokládejte, že vstupní situace je skutečnou situací ve hře (např. není
# možné, aby se někde objevila stejná karta dvakrát).

def can_move(cascades, cells, foundation):
    movable = unite(cells, cascades)
    if movable == []:
        return False
    elif len(movable) != len(cascades) + len(cells):
        return True
    for cur_num, cur_suit in movable:
        for casc_num, casc_suit in cascades:
            # suit // 2: 0, 1 -> 0; 2, 3 -> 1
            # /\ + 1 % 2: 1 -> 0, 0 -> 1
            if cur_num == casc_num - 1 and\
                    (cur_suit + 2) // 2 % 2 == casc_suit // 2 % 2:
                return True
        for found in foundation:
            if found is None:
                if cur_num == ACE:
                    return True
                continue
            found_num, found_suit = found
            if found_suit == cur_suit and found_num == cur_num - 1:
                return True
    return False


def unite(list1, list2):
    ans = []
    for src in list1, list2:
        for card in src:
            if card is not None:
                ans.append(card)
    return ans


def main():
    cascades = [(2, HEARTS), (3, HEARTS), (7, CLUBS), (8, CLUBS)]
    cells = [(2, CLUBS), (3, CLUBS), (4, CLUBS)]
    foundations = [None, None, None, None]
    assert can_move(cascades, cells, foundations)

    cells = [(2, DIAMONDS), (3, DIAMONDS), (4, DIAMONDS)]
    assert not can_move(cascades, cells, foundations)

    cells = [(2, DIAMONDS), (4, SPADES), (3, HEARTS)]
    assert not can_move(cascades, cells, foundations)

    cascades = [None, None, None, None]
    cells = [None, None, None, None, None, None, None, None]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert not can_move(cascades, cells, foundations)

    cascades = [(JACK, DIAMONDS), None, (JACK, CLUBS), (9, DIAMONDS)]
    cells = [(8, DIAMONDS)]
    foundations = [(6, DIAMONDS), (10, SPADES), (ACE, CLUBS), (10, HEARTS)]
    assert can_move(cascades, cells, foundations)

    cascades = [(KING, SPADES), (4, CLUBS), (KING, CLUBS), (3, CLUBS)]
    cells = [(ACE, CLUBS)]
    foundations = [(JACK, DIAMONDS), (2, HEARTS), (6, SPADES), None]
    assert can_move(cascades, cells, foundations)

    cascades = [(9, CLUBS), (7, DIAMONDS), (3, HEARTS), (KING, CLUBS)]
    cells = [(8, SPADES)]
    foundations = [(7, SPADES), (5, DIAMONDS), (ACE, HEARTS), (5, CLUBS)]
    assert can_move(cascades, cells, foundations)

    cascades = [None, None, None, None]
    cells = [(1, HEARTS), None, None, None, None, None, None, None]
    foundations = [(ACE, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert can_move(cascades, cells, foundations)

    cascades = [None, None, None, None]
    cells = [(1, HEARTS), None, None, None, None, None, None, None]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert can_move(cascades, cells, foundations)

    cascades = [(1, HEARTS), None, None, None]
    cells = [None, None, None, None, None, None, None, None]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert can_move(cascades, cells, foundations)

    cascades = [(5, SPADES), None, None, None]
    cells = [(4, HEARTS), None, None, None, None, None, None, None]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert can_move(cascades, cells, foundations)

    cascades = [None, None, None, None]
    cells = [(ACE, HEARTS), None, None, None, None, None, None, None]
    foundations = [None, (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert can_move(cascades, cells, foundations)

    cascades = [(1, HEARTS)]
    cells = [(QUEEN, HEARTS), (QUEEN, DIAMONDS), (QUEEN, SPADES)]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert not can_move(cascades, cells, foundations)

    cascades = [(QUEEN, HEARTS), (QUEEN, DIAMONDS), (QUEEN, SPADES)]
    cells = [(1, HEARTS)]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (KING, SPADES),
                   (KING, CLUBS)]
    assert not can_move(cascades, cells, foundations)

    cascades = [(6, SPADES), (ACE, CLUBS), (9, SPADES), (JACK, SPADES)]
    cells = [(8, CLUBS)]
    foundations = [(9, HEARTS), (ACE, SPADES), None, (10, DIAMONDS)]
    assert can_move(cascades, cells, foundations)

    cascades = [(8, CLUBS), (JACK, SPADES), (6, CLUBS), (QUEEN, CLUBS)]
    cells = [(7, CLUBS)]
    foundations = [(KING, HEARTS), (KING, DIAMONDS), (10, SPADES), (5, CLUBS)]
    assert can_move(cascades, cells, foundations)


if __name__ == '__main__':
    main()
