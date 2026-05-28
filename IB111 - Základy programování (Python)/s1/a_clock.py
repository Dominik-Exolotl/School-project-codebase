from ib111 import week_00  # noqa
from turtle import done, forward, right, setheading, penup, pendown
from math import sin, pi, sqrt


# Napište proceduru ‹clock›, která pomocí želví grafiky vykreslí ciferník
# hodin s ručičkami v následující podobě:
#
# • ciferník má tvar dvanáctiúhelníku postaveného „na špičku“ s délkou
#   strany rovnou ‹side›, vrcholy dvanáctiúhelníku tedy odpovídají číslicím;
# • ručičky ukazují čas zadaný ve formátu UNIX Epoch Time, tj. jako
#   počet sekund od 1. 1. 1970, 0.00:00, v parametru ‹epoch_time›;
# • sekundová ručička je znázorněna čarou o délce 1,8násobku ‹side›;
# • minutová ručička je znázorněna prázdným obdélníkem o délce
#   1,6násobku ‹side› a šířce dvacetiny ‹side›;
# • hodinová ručička je znázorněna prázdným obdélníkem o délce
#   1,4násobku ‹side› a šířce desetiny ‹side›;
# • pro ručičky ve tvaru obdélníku platí, že vzdálenost mezi středem ciferníku
#   a kratší stranou obdélníku je polovina jeho šířky.
#
# Parametr ‹epoch_time› je vždy celé číslo, parametr ‹side› je kladné „reálné“
# číslo (typu ‹float›).
#
# Minutová a hodinová ručička se neposunují skokově, ale (v rámci možností)
# spojitě, tj. například v čase 13.30:00 je hodinová ručička přesně
# v polovině úhlu mezi jedničkou a dvojkou.
#
# Testovací prostředí želví grafiky podporuje pouze procedury ‹forward›,
# ‹backward›, ‹right›, ‹left›, ‹penup›, ‹pendown›, ‹setheading›.
# Použití procedur ‹speed›, ‹delay› a ‹done› se sice nepovažuje za chybu,
# ale budou v testech ignorovány, tj. «nebudou mít žádný efekt».

def clock(epoch_time, side):
    seconds = epoch_time % 60
    minutes = epoch_time // 60 % 60
    hours = epoch_time // 3600 % 12

    hand(side * 1.4, side * 0.1, hours * 30 + minutes * 0.5)
    hand(side * 1.6, side * 0.05, minutes * 6 + seconds * 0.1)
    hand(side * 1.8, 0, seconds * 6)

    setheading(270)
    forward(side / (2 * sin(pi / 12)))
    right(105)
    pendown()
    for _ in range(12):
        forward(side)
        right(30)


def hand(length, width, angle):
    penup()
    setheading(-135 - angle)
    forward((width / 2.0) * sqrt(2))
    right(45)
    pendown()
    for i in range(4):
        right(90)
        forward(length if i % 2 == 0 else width)
    penup()
    right(135)
    forward((width / 2.0) * sqrt(2))


def main():
    clock(1661081862, 150.0)
    done()


if __name__ == '__main__':
    main()
