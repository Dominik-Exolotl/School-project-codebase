from ib111 import week_01  # noqa
from math import trunc


# † Napište predikát, který určí, jsou-li 2 čísla spřátelená
# (amicable). Spřátelená čísla jsou dvě přirozená čísla taková, že
# součet všech kladných dělitelů jednoho čísla (kromě čísla
# samotného) se rovná druhému číslu, a naopak – součet všech
# dělitelů druhého čísla (kromě něho samotného) se rovná prvnímu.

def amicable(a, b):
    return div_sum(b) == a and div_sum(a) == b


def div_sum(num):
    if num == 1:
        return 0
    ans = 0
    for i in range(2, trunc(num ** 0.5) + 1):
        if num % i == 0:
            ans += i + num // i
    return ans + 1


def is_prime(i):
    for j in range(2, trunc(i ** 0.5) + 1):
        if i % j == 0:
            return False
    return True


def main():
    assert not amicable(136, 241)
    assert not amicable(1, 1)
    assert amicable(220, 284)
    assert amicable(1184, 1210)
    assert amicable(2620, 2924)
    assert not amicable(1190, 1212)
    assert not amicable(349, 234)


if __name__ == "__main__":
    main()
