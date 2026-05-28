# from ib111 import week_06  # noqa


# † Napište (čistou) funkci, která na vstupu dostane průřez krajiny a
# spočte, kolik vody se v dané krajině udrží, bude-li na ni
# neomezeně pršet. Krajina je reprezentována sekvencí celých
# nezáporných čísel, kde každé reprezentuje výšku jednoho úseku.
# Všechny úseky jsou stejně široké a mimo popsaný úsek krajiny je
# všude výška 0.
#
# Například krajina ‹[3, 1, 2, 3, 2]› dokáže udržet 3 jednotky vody
# (mezi prvním a čtvrtým segmentem):
#
#   ┌───┐       ┌───┐
#   │   │       │   │
#   │   │   ┌───┤   ├───┐
#   │   │   │   │   │   │
#   │   ├───┤   │   │   │
#   │   │   │   │   │   │
#   └───┴───┴───┴───┴───┘
#     3   1   2   3   2

def lakes(land: list[int]) -> int:
    # find the left-most peak and right-most peak, send them into flood
    # in flood, start to sum up what would be flooded,
    # and if a higher peak is found, start two flood functions:
    # flood(start, new) and flood(new, end)
    start, end = 0, 0
    for i, height in enumerate(land):
        if (i == 0 or land[i-1] < height) and\
                (i == len(land) - 1 or land[i+1] < height):
            start = i
            break

    for i in range(len(land) - 1, -1, -1):
        if (i == 0 or land[i-1] < land[i]) and\
                (i == len(land) - 1 or land[i+1] < land[i]):
            end = i
            break
    return flood(start, end, land) 


def flood(start: int, end: int, land: list[int]) -> int:
    if end - start <= 1:
        return 0
    sum_ = 0
    lower = start if land[start] < land[end] else end
    highest = lower
    for i in range(start + 1, end):
        if land[i] > land[highest]:
            highest = i
        sum_ += land[lower] - land[i]
    return (sum_
            if (land[highest] < land[lower] or highest in {start, end})
            else flood(start, highest, land) + flood(highest, end, land))


def main() -> None:
    land = [0, 0, 0]
    assert lakes(land) == 0
    assert land == [0, 0, 0]

    assert lakes([20, 0, 1]) == 1
    assert lakes([1, 2, 3, 2, 1]) == 0
    assert lakes([3, 1, 2, 3, 2]) == 3
    assert lakes([2, 0, 1, 3, 2]) == 3
    assert lakes([4, 3, 2, 1, 0, 4]) == 10
    assert lakes([5, 6, 0, 3, 2, 5, 4, 1, 4, 2, 1, 3]) == 16

    land = [4, 3, 2, 3, 1, 4, 5, 5, 3, 2, 1, 3]
    assert lakes(land) == 10
    assert land == [4, 3, 2, 3, 1, 4, 5, 5, 3, 2, 1, 3]


if __name__ == '__main__':
    main()
