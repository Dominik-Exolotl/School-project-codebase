from ib111 import week_05  # noqa
from math import floor


# V tomto úkolu se budeme zabývat skladem zboží. Zboží je ve skladu uloženo po
# balících, které reprezentujeme trojicemi hodnot: množství (počet jednotek)
# zboží, jednotková cena zboží a datum exspirace. Všechny tři hodnoty budou
# vždy kladná celá čísla, přičemž datum exspirace bude vždy zadáno tak,
# aby jeho zápis v desítkové soustavě byl ve formátu ‹YYYYMMDD› dle ISO 8601.

Package = tuple[int, int, int]  # amount, price, expiration date


# Obsah skladu budeme reprezentovat seznamem balíků, přičemž tento seznam bude
# vždy seřazen sestupně dle data exspirace. (Je zájmem společnosti, které sklad
# patří, aby se jako první prodaly balíky, jejichž konec trvanlivosti se blíží;
# přitom balíky budeme prodávat od konce seznamu.)
#
# Nejprve implementujte funkci ‹remove_expired›, která ze skladu odstraní
# všechny balíky s prošlou trvanlivostí (tj. ty, jejichž datum exspirace
# předchází dnešnímu datu ‹today›, které je zadáno stejně jak je popsáno výše).
# Funkce vrátí seznam odstraněných balíků v opačném pořadí, než byly umístěny
# ve skladu.

def remove_expired(warehouse: list[Package],
                   today: int) -> list[Package]:
    ans: list[Package] = []
    for i in range(len(warehouse) - 1, -1, -1):
        (_, _, exp_date) = warehouse[i]
        if today <= exp_date:
            break
        ans.append(warehouse.pop())
    return ans


# Dále pak implementujte funkci ‹try_sell›, která uskuteční prodej při zadaném
# maximálním množství ‹max_amount› a zadané maximální průměrné jednotkové ceně
# ‹max_price›. Přitom je cílem prodat co nejvíce zboží (v rámci respektování
# zadaných limitů). Prodávat je možno jak celé balíky, tak i jen jejich části;
# je tedy dovoleno existující balík rozbalit a odebrat z něj jen několik
# jednotek zboží (tím vlastně z jednoho balíku vzniknou dva – jeden zůstane ve
# skladu, druhý se dostane ke kupci). Je ovšem třeba postupovat tak, že se
# balíky odebírají pouze z konce seznamu reprezentujícího sklad – tj. není
# možno prodat balík (nebo jeho část), aniž by předtím byly prodány všechny
# balíky nacházející se v seznamu za ním. Funkce vrátí seznam balíků, které se
# dostaly ke kupci, a to v tom pořadí, jak se postupně ze skladu odebíraly.
#
# Pro příklad uvažujme sklad s následujícími balíky (datum exspirace zde
# neuvádíme, horní číslo je množství, spodní cena; pořadí balíků odpovídá
# seřazení seznamu, prodáváme tedy „zprava“):
#
#  ╭─────╮  ╭─────╮  ╭─────╮  ╭─────╮
#  │ 200 │  │  90 │  │ 100 │  │  42 │
#  ├─────┤  ├─────┤  ├─────┤  ├─────┤
#  │ 158 │  │  14 │  │  17 │  │  9  │
#  ╰─────╯  ╰─────╯  ╰─────╯  ╰─────╯
#     D        C        B        A
#
# • Pokud by přišel požadavek na prodej s maximálním množstvím 500 a maximální
#   průměrnou jednotkovou cenou 9, pak se prodá pouze celý balík ‹A›.
# • Pokud by místo toho byla požadovaná maximální průměrná cena 12, pak se
#   prodá celý balík ‹A› a 25 jednotek zboží z balíku ‹B›.
#   (Balík ‹B› se tedy rozdělí: ve skladu zůstane balík s množstvím 75, ke
#   kupci se dostane balík s množstvím 25.)
# • Pokud by byla požadovaná maximální průměrná cena 14, pak se prodá celý
#   balík ‹A› a 70 jednotek zboží z balíku ‹B›.
# • Pokud by byla požadovaná maximální průměrná cena 15, pak se prodají celé
#   balíky ‹A›, ‹B› a ‹C›.
# • Pokud by byla požadovaná maximální průměrná cena 16, pak se prodají celé
#   balíky ‹A›, ‹B›, ‹C› a dvě jednotky zboží z balíku ‹D›.
# • Konečně pro maximální průměrnou cenu 81 se prodají všechny balíky.

def try_sell(warehouse: list[Package],
             max_amount: int, max_price: int) -> list[Package]:

    if max_amount == 0:
        return []

    idx, summ, count = find_last_poss(
        warehouse, max_amount, max_price)

    ans = [warehouse.pop() for _ in range(len(warehouse) - idx - 1)]

    if len(warehouse) > 0:
        amnt, price, exp_date = warehouse[idx]
        maximum = min(max_amount - count, amnt)
        if (summ + maximum * price) / (count + maximum) <= max_price:
            add_amnt = maximum
        else:
            add_amnt = (max_price * count - floor(summ)) // (price - max_price)
        if add_amnt > 0:
            ans.append((add_amnt, price, exp_date))
            warehouse[idx] = (amnt - add_amnt, price, exp_date)
    return ans


def find_last_poss(warehouse: list[Package],
                   max_amnt: int, max_price: int
                   ) -> tuple[int, float, int]:
    summ, count = 0.0, 0
    last_idx, last_summ, last_div = len(warehouse), 0.0, 0
    for i in range(len(warehouse) - 1, -1, -1):
        amnt, price, _ = warehouse[i]
        if amnt > max_amnt - count:
            if (summ + price * (max_amnt - count)) / max_amnt <= max_price:
                last_idx, last_summ, last_div = i + 1, summ, count
            break
        summ, count = summ + amnt * price, count + amnt
        if summ / count <= max_price:
            last_idx, last_summ, last_div = i, summ, count
    return last_idx - 1, last_summ, last_div


def main() -> None:
    pkgD = (200, 158, 20771023)
    pkgC = (90, 14, 20220202)
    pkgB = (100, 17, 20220202)
    pkgA = (42, 9, 20211111)
    pkgs = [pkgD, pkgC, pkgB, pkgA]

    store = pkgs.copy()
    assert remove_expired(store, 20230101) == [pkgA, pkgB, pkgC]
    store = pkgs.copy()

    assert try_sell(store, 500, 9) == [pkgA]
    assert store == [pkgD, pkgC, pkgB]

    store = pkgs.copy()
    assert try_sell(store, 500, 12) == [pkgA, (25, 17, 20220202)]
    assert store == [pkgD, pkgC, (75, 17, 20220202)]

    store = pkgs.copy()
    assert try_sell(store, 500, 14) == [pkgA, (70, 17, 20220202)]
    assert store == [pkgD, pkgC, (30, 17, 20220202)]

    store = pkgs.copy()
    assert try_sell(store, 500, 15) == [pkgA, pkgB, pkgC]
    assert store == [pkgD]

    store = pkgs.copy()
    assert try_sell(store, 500, 16) == [pkgA, pkgB, pkgC, (2, 158, 20771023)]
    assert store == [(198, 158, 20771023)]

    store = pkgs.copy()
    assert try_sell(store, 500, 81) == [pkgA, pkgB, pkgC, pkgD]
    assert store == []

    store = [(2662251264, 32951, 56130124), (35145, 242, 43050101),
             (48, 7075, 20000123), (1821821278, 57, 19990101),
             (15041, 15220, 19700219)]
    try_sell(store, 35736, 11931)
    assert store == [(2662251264, 32951, 56130124), (35145, 242, 43050101),
                     (48, 7075, 20000123), (1821800583, 57, 19990101)]

    store = [(3842030123, 62318, 69550518),
             (1, 59587, 19950106), (190, 5797, 19160421)]
    assert try_sell(store, 29791609018857619851464735591971966049, 6129)\
        == [(190, 5797, 19160421), (1, 59587, 19950106)]
    assert store == [(3842030123, 62318, 69550518)]

    store = [pkgD, pkgC, pkgB, pkgA]
    try_sell(store, 100, 10)
    assert store == [pkgD, pkgC, (94, 17, 20220202)]

    store = [(1, 2, 20000101), (2, 1, 20000101)]
    assert try_sell(store, 1, 1) == [(1, 1, 20000101)]
    assert store == [(1, 2, 20000101), (1, 1, 20000101)]

    store = [(200, 158, 20771023), (90, 14, 20220202),
             (100, 17, 20220202), (42, 9, 20211111)]
    assert try_sell(store, 500, 8) == []
    assert store == [(200, 158, 20771023), (90, 14, 20220202),
                     (100, 17, 20220202), (42, 9, 20211111)]

    store = [(1, 2, 20000101), (2, 1, 20000101)]
    assert try_sell(store, 2, 2) == [(2, 1, 20000101)]
    assert store == [(1, 2, 20000101)]

    store = [(1, 2, 20000101), (2, 1, 20000101)]
    assert try_sell(store, 3, 1) == [(2, 1, 20000101)]
    assert store == [(1, 2, 20000101)]

    store = [(1, 2, 20000101), (2, 1, 20000101)]
    assert try_sell(store, 0, 1) == []
    assert store == [(1, 2, 20000101), (2, 1, 20000101)]

    store = []
    assert try_sell(store, 100, 100) == []
    assert store == []

    pkgE = (100, 15, 20240101)
    pkgF = (100, 30, 20240101)
    pkgG = (100, 45, 20240101)
    pkgH = (100, 60, 20240101)
    pkgI = (100, 75, 20240101)
    pkgJ = (100, 90, 20240101)

    store = [pkgJ, pkgI, pkgH, pkgG, pkgF, pkgE]
    assert try_sell(store, 600, 45) == [pkgE, pkgF, pkgG, pkgH, pkgI]
    assert store == [pkgJ]

    store = [pkgJ, pkgI, pkgH, pkgG, pkgF, pkgE]
    assert try_sell(store, 500, 53) == [pkgE, pkgF, pkgG, pkgH, pkgI]
    assert store == [pkgJ]

    store = [pkgJ, pkgI, pkgH, pkgG, pkgF, pkgE]
    assert try_sell(store, 600, 52) == [pkgE, pkgF, pkgG, pkgH, pkgI,
                                        (92, 90, 20240101)]
    assert store == [(8, 90, 20240101)]

    store = [pkgI, pkgH, pkgG, pkgF, pkgE]
    assert try_sell(store, 500, 45) == [pkgE, pkgF, pkgG, pkgH, pkgI]
    assert store == []

    store = [pkgI, pkgH, pkgG, pkgF, pkgE]
    assert try_sell(store, 600, 45) == [pkgE, pkgF, pkgG, pkgH, pkgI]
    assert store == []

    store = [pkgI, pkgH, pkgG, pkgF, pkgE]
    assert try_sell(store, 500, 50) == [pkgE, pkgF, pkgG, pkgH, pkgI]
    assert store == []

    store = [(100, 0, 20240101),
             pkgJ, pkgI, pkgH, pkgG, pkgF, pkgE,
             (100, 105, 20240101), (100, 120, 20240101), (100, 135, 20240101),
             (100, 150, 20240101), (100, 165, 20240101), (100, 180, 20240101)
             ]
    try_sell(store, 1500, 90)
    assert store == []

    store = [(1000000000000000, 0, 20240101),
             (1000000000000000, 150000000000000, 20240101),
             (1000000000000000, 300000000000000, 20240101),
             (1000000000000000, 450000000000000, 20240101),
             (1000000000000000, 600000000000000, 20240101),
             (1000000000000000, 750000000000000, 20240101),
             (1000000000000000, 900000000000000, 20240101),
             (1000000000000000, 1050000000000000, 20240101),
             (1000000000000000, 1200000000000000, 20240101),
             (1000000000000000, 1350000000000000, 20240101),
             (1000000000000000, 1500000000000000, 20240101),
             (1000000000000000, 1650000000000000, 20240101),
             (1000000000000000, 1800000000000000, 20240101),
             ]
    try_sell(store, 15000000000000000, 900000000000000)
    assert store == []

    store = [pkgD, pkgC, pkgB, pkgA]
    assert try_sell(store, 200, 9) == [pkgA]
    assert store == [pkgD, pkgC, pkgB]

    # add / check tests:
    # entirety of warehouse to be sold:
    #   summ of packages equals max_amount -
    #   average price of packages equals max_price -
    #   both equal maxes -
    #   both above -
    # entirety except for one:
    #   parts not sold because of price -
    #   parts not sold because of max_amount -
    #   no part sold because of price -
    #   no part sold because of amount-
    # one is to be bought:
    #   completely because of price -
    #   completely because of amount -
    #   partially because of amount -
    # none is to be bought:
    #   because of price -
    #   because of amount -
    # empty store -
    # extremely large warehouse that can only be sold because of a cheap
    # package at the end, which cannot be sold whole because of amount

    # tests from last year
    store = [(200, 158, 20771023), (90, 14, 20220202),
             (100, 17, 20220202), (42, 9, 20211111)]
    assert try_sell(store, 100, 15) == [pkgA, (58, 17, 20220202)]

    store = [(200, 158, 20771023), (90, 14, 20220202),
             (100, 17, 20220202), (42, 9, 20211111)]
    remove_expired(store, 20771224)

    store = [(200, 158, 20771023), (90, 14, 20220202),
             (100, 17, 20220202), (42, 9, 20211111)]
    try_sell(store, 100, 15)
    assert store == [(200, 158, 20771023), (90, 14, 20220202),
                     (42, 17, 20220202)]

    store = [(200, 158, 20771023), (90, 14, 20220202),
             (100, 17, 20220202), (42, 9, 20211111)]
    remove_expired(store, 20771224) == [pkgA, pkgB, pkgC, pkgD]
    assert store == []

    store = [(200, 158, 20771023), (90, 14, 20220202),
             (100, 17, 20220202), (42, 9, 20211111)]
    assert try_sell(store, 500, 81) == [pkgA, pkgB, pkgC, pkgD]
    assert store == []

    store = []
    remove_expired(store, 20211111)

    store = [(1291645532, 2932494114, 90471203)]
    assert try_sell(store, 1291645532, 2932494114) ==\
        [(1291645532, 2932494114, 90471203)]
    assert store == []

    store = pkgs.copy()
    assert try_sell(store, 100, 15) == [pkgA, (58, 17, 20220202)]

    store = [(1, 1, 20000101), (1, 3, 20000101)]
    assert try_sell(store, 2, 2) == [(1, 3, 20000101), (1, 1, 20000101)]
    assert store == []

    store = [(1, 1, 20000101), (1, 1, 20000101), (1, 4, 20000101)]
    assert try_sell(store, 3, 3) ==\
        [(1, 4, 20000101), (1, 1, 20000101), (1, 1, 20000101)]
    assert store == []

    store = [(1, 1, 20000101), (1, 3, 20000101),
             (1, 2, 20000101), (1, 4, 20000101)]
    assert try_sell(store, 4, 3) ==\
        [(1, 4, 20000101), (1, 2, 20000101),
         (1, 3, 20000101), (1, 1, 20000101)]
    assert store == []

    store = [(1, 1, 20000101), (1, 4, 20000101), (1, 1, 20000101)]
    assert try_sell(store, 3, 2) ==\
        [(1, 1, 20000101), (1, 4, 20000101), (1, 1, 20000101)]
    assert store == []

    store = [(1, 1, 20920101), (37221, 153, 20200101),
             (246, 1, 20000101)]
    try_sell(store, 37468, 152)
    assert store == []

    store = [(1000, 200, 00000000), (200, 1, 20920101),
             (37221, 153, 20200101), (246, 1, 20000101)]
    try_sell(store, 37468, 152)
    assert len(store) == 2


if __name__ == '__main__':
    main()
