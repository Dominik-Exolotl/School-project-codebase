from ib111 import week_11  # noqa


# Napište (čistou) funkci, která dostane na vstup řetězec složený
# pouze z číslic od 1 do 9 včetně a vrátí množinu všech možných IPv4
# adres, z nichž tento řetězec mohl vzniknout vynecháním teček.
# Za IPv4 adresu považujeme řetězec tvořený čtyřmi čísly v rozsahu
# od ‹0› po ‹255› včetně oddělenými tečkami. Například řetězec
# ‹25525511135› mohl vzniknout výše popsaným způsobem z adres
# ‹255.255.11.135› a ‹255.255.111.35›.

def ipv4_restore(digits: str) -> set[str]:
    # ipv4_rec(digs, idx) which tries all possible numbers lesser than 256
    return set([string for string in restore_seq_rec(digits, 0, 255, 0, set(), "") if len(string.split(".")) == 4])


def restore_seq_rec(digits: str, low: int, high: int,
                    idx: int, ans: set[str], cur: str) -> set[str]:
    if idx == len(digits):
        ans.add(cur)
        return ans
    num_str = ''
    for i in range(idx, len(digits)):
        num_str += digits[i]
        if to_base(num_str, 10) > high:
            break
        if low <= to_base(num_str, 10):
            next = cur + ('.' if cur != '' else '') + num_str
            if len(next.split(".")) <= 4:
                restore_seq_rec(digits, low, high, i + 1, ans, next)
    return ans


THIS_PAINS_ME = {'0': 0, '1': 1, '2': 2, '3': 3, '4': 4,
                 '5': 5, '6': 6, '7': 7, '8': 8, '9': 9}


def to_base(digits: str, base: int) -> int:
    ans = 0
    for i in range(len(digits)):
        ans += THIS_PAINS_ME.get(digits[i], 0) * base ** (len(digits) - i - 1)
    return ans


def main() -> None:
    assert ipv4_restore("25525511135") == {"255.255.11.135", "255.255.111.35"}
    assert ipv4_restore("1111") == {"1.1.1.1"}
    assert ipv4_restore("555") == set()
    assert ipv4_restore("11112") \
        == {"1.1.1.12", "1.1.11.2", "1.11.1.2", "11.1.1.2"}


if __name__ == '__main__':
    main()
