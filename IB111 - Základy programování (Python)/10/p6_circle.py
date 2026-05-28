from ib111 import week_10  # noqa


# Napište (čistou) funkci, která dostane na vstupu množinu čísel a
# vrátí délku nejdelšího šestnáctkového kruhu, který se z nich dá
# vytvořit. Pokud se žádný kruh vytvořit nedá, vrátí 0.

# Šestnáctkový kruh je posloupnost čísel (bez opakování) taková, že
# každé další číslo začíná v šestnáctkovém zápisu stejnou cifrou,
# jakou končí číslo předchozí. Navíc první číslo v posloupnosti
# začíná stejnou číslicí, jakou končí poslední číslo.

def hex_circle(numbers: set[int]) -> int:
    return hex_circle_rec(list(numbers), set(), [], None)


def hex_circle_rec(numbers: list[int], cur: set[int], chain: list[int],
                   last: int | None) -> int:
    maximum = 0
    if len(chain) > 0 and chain[-1] % 16 == first_digit(chain[0], 16):
        maximum = len(chain)
    for i, num in enumerate(numbers):
        if i not in cur and (first_digit(num, 16) == last or last is None):
            cur_set, cur_chain = cur.copy(), chain.copy()
            cur_set.add(i)
            cur_chain.append(num)
            maximum = max(hex_circle_rec(numbers, cur_set,
                                         cur_chain, num % 16), maximum)
    return maximum


def first_digit(x: int, y: int) -> int:
    while x // y > 0:
        x //= y
    return x


def main() -> None:
    assert hex_circle(set()) == 0
    assert hex_circle({0xabc, 0x123}) == 0
    assert hex_circle({0xabcd, 0xdef, 0xfa}) == 3
    assert hex_circle({0xaba}) == 1
    assert hex_circle({0xabc, 0xca, 0xcd, 0xda}) == 3

    hexes = {0xabc, 0xca, 0xacd, 0xda}
    assert hex_circle(hexes) == 4
    assert hexes == {0xabc, 0xca, 0xacd, 0xda}


if __name__ == '__main__':
    main()
