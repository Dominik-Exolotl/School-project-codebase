from ib111 import week_02  # noqa


# Napište funkci ‹delete_to_maximal›, která pro dané číslo ‹number›
# najde největší možné číslo, které lze získat smazáním jedné
# desítkové cifry.


def delete_to_maximal(number):
    ans = number // 10
    order = 1
    while 10 ** (order - 2) < ans:
        cur = delete_digit(number, order)
        if cur > ans:
            ans = cur
        order += 1
    return ans 
    

# Napište funkci ‹delete_k_to_maximal›, která pro dané číslo
# ‹number› najde největší možné číslo, které lze získat smazáním
# (vynecháním) ‹k› desítkových cifer.

def delete_k_to_maximal(number, k):
    for _ in range(k):
        ans = number // 10
        order = 1
        while 10 ** (order - 2) < ans:
            cur = delete_digit(number, order)
            if cur > ans:
                ans = cur
            order += 1
        number = ans
    return ans 
    


def delete_digit(number, k):
    return (number // 10 ** k) * 10 ** (k - 1) + number % 10 ** (k - 1)


def main():
    assert delete_to_maximal(54) == 5
    assert delete_to_maximal(45) == 5
    assert delete_to_maximal(100) == 10
    assert delete_to_maximal(123) == 23
    assert delete_to_maximal(4312) == 432
    assert delete_to_maximal(1231) == 231
    assert delete_to_maximal(2331) == 331

    assert delete_k_to_maximal(2331, 2) == 33
    assert delete_k_to_maximal(22331, 2) == 331
    assert delete_k_to_maximal(12345, 4) == 5
    assert delete_k_to_maximal(1234554321, 8) == 55
    assert delete_k_to_maximal(123123123123, 4) == 33123123
    assert delete_k_to_maximal(123321123321, 4) == 33223321
    assert delete_k_to_maximal(11181118111, 9) == 88


if __name__ == "__main__":
    main()
