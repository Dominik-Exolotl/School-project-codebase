from ib111 import week_10  # noqa


# Napište predikát, který dostane na vstupu množinu čísel ⟦M⟧ a
# délku ⟦n⟧ a rozhodne, existuje-li navazující posloupnost čísel
# délky právě ⟦n⟧. Navazující posloupnost je taková, kde každé další
# číslo začíná v jedenáctkovém zápisu stejnou číslicí, jakou končí
# předchozí. Čísla se v posloupnosti nesmí opakovat.

def elven_chain(numbers: set[int], length: int) -> bool:
    return elven_chain_rec(list(numbers), length, set(), None)


def elven_chain_rec(numbers: list[int], length: int,
                    cur: set[int], last: int | None) -> bool:
    if length == 0:
        print(length, ":", cur,  numbers)
        return True
    for i, num in enumerate(numbers):
        if i not in cur and (first_digit(num, 11) == last or last is None):
            cur_set = cur.copy()
            cur_set.add(i)
            if elven_chain_rec(numbers, length - 1, cur_set, num % 11):
                print(length, ":", cur_set,  numbers)
                return True
    return False


def first_digit(x: int, y: int) -> int:
    while x // y > 0:
        x //= y
    return x


def main() -> None:
    assert elven_chain(set(), 0)
    assert elven_chain({1}, 1)
    assert elven_chain({146, 12}, 2)
    assert elven_chain({146, 23}, 2)
    assert not elven_chain({146, 11}, 2)
    assert not elven_chain({146, 13}, 2)
    assert not elven_chain({2, 13}, 3)

    numbers = {146, 12}
    assert elven_chain(numbers, 2)
    assert numbers == {146, 12}

    
    numbers = {1, 7, 11}
    length  = 2
    assert not elven_chain( numbers, length )


if __name__ == '__main__':
    main()
