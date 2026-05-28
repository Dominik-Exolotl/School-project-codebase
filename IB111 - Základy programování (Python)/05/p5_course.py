from ib111 import week_05  # noqa

# Známky studentů z jednoho předmětu jsou uloženy ve slovníku, kde
# klíčem je UČO studenta a hodnotou je známka zadaná jako písmeno.
# Možná hodnocení jsou 'A' až 'F', dále, 'N', 'P', 'X', 'Z' a '-'.

# Napište čistou funkci ‹modus›, jejímž vstupem bude slovník známek
# a výstupem bude jejich modus, tedy nejčastější hodnota.
# Předpokládejte, že známek se stejnou četností může být více, takže
# funkce bude vždy vracet množinu známek, a to i v případě, že je
# nejčastější hodnota určena jednoznačně. V případě, že je vstupní
# slovník prázdný, bude výstupem prázdný seznam.


def modus(marks: dict[int, str]) -> set[str]:
    if marks == {}:
        return set()
    counts: dict[str, int] = {}
    for mark in marks.values():
        counts[mark] = 0 if mark not in counts else counts[mark] + 1
    ans: set[str] = set()
    maximum = max(counts.values())
    for mark in counts.keys():
        if counts[mark] == maximum:
            ans.add(mark)
    return ans


# Dále napište predikát ‹check›, který ověří, že známky jsou
# smysluplné, tedy že odpovídají buďto předmětu ukončenému zkouškou
# (známky 'A' - 'F', nebo 'X'), kolokviem (známky 'P' nebo 'N'),
# anebo zápočtem (známky 'Z' nebo 'N'). Hodnocení '-' je možné
# u jakéhokoliv způsobu hodnocení. Klasifikované zápočty
# neuvažujeme.

EXAM = {'A', 'B', 'C', 'D', 'E', 'F', 'X'}
COLLOQ = {'P', 'N'}
CREDIT = {'Z', 'N'}


def check(marks: dict[int, str]) -> bool:
    types: list[set[str]] = [EXAM, COLLOQ, CREDIT]
    for mark in marks.values():
        if mark == '-':
            continue
        for i in range(len(types) - 1, -1, -1):
            if mark not in types[i]:
                ext_pop(types, i)
    return len(types) > 0


def ext_pop(my_list: list[set[str]], i: int) -> None:
    my_list[i], my_list[-1] = my_list[-1], my_list[i]
    my_list.pop()
    return None


def main() -> None:
    assert modus({}) == set()
    assert modus({100000: 'P'}) == {'P'}
    assert modus({100000: 'A', 100001: 'B', 100002: 'A'}) == {'A'}
    assert modus({100000: 'A', 100001: 'B', 100002: 'A', 100003: 'B'}) \
           == {'A', 'B'}
    assert check({})
    assert check({100000: 'P'})
    assert check({100000: '-'})
    assert check({100000: 'A', 100001: 'B', 100002: 'A'})
    assert check({100000: 'A', 100001: 'B', 100002: 'A', 100003: 'B'})
    assert not check({100000: 'A', 100001: 'B', 100002: 'A', 100003: 'N'})
    assert not check({100000: 'P', 100001: 'N', 100002: 'Z', 100003: '-'})
    assert not check({0: 'X', 1: 'N'})


if __name__ == "__main__":
    main()
