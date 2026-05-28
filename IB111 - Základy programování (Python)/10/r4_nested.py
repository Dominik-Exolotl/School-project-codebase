from ib111 import week_10  # noqa

# † Z přednášky již znáte vnořený seznam čísel ‹NestedList›:

NestedList = list['int | NestedList']


# Napište proceduru, která na vstupu dostane ‹NestedList› celých
# čísel a upraví ho tak, aby v něm byla čísla seřazená vzestupně
# napříč všemi vnitřními seznamy. Například seznam ‹[[4, 7, 1], [],
# [8], [0, 5]]› se použitím této procedury změní na ‹[[0, 1, 4], [],
# [5], [7, 8]]›.

def sort_nested(list_of_lists: NestedList) -> None:
    my_list = sorted(get_list(list_of_lists))
    assign(list_of_lists, my_list)


def assign(cur: NestedList, my_sorted: list[int]) -> None:
    for i in range(len(cur) - 1, -1, -1):
        if isinstance(cur[i], int):
            cur[i] = my_sorted.pop()
        else:
            assign(cur[i], my_sorted)


def get_list(cur: int | NestedList) -> list[int]:
    if isinstance(cur, int):
        return [cur]
    ans: list[int] = []
    for next in cur:
        ans.extend(get_list(next))
    return ans


# def sort_nested(list_of_lists: NestedList) -> None:
#     ideal solution goes through the nestedList using a stack of calls
#     sorts the list 
#     my_list = sorted(get_list(list_of_lists))
#     assign(list_of_lists, my_list)


# def get_n_assign(cur: list[NestedList])


# def assign(cur: NestedList, my_sorted: list[int]) -> None:
#     for i in range(len(cur) - 1, -1, -1):
#         if isinstance(cur[i], int):
#             cur[i] = my_sorted.pop()
#         else:
#             assign(cur[i], my_sorted)


# def get_list(cur: int | NestedList) -> list[int]:
#     if isinstance(cur, int):
#         return [cur]
#     ans: list[int] = []
#     for next in cur:
#         if is
#         ans.extend(get_list(next))
#     return ans


def main() -> None:
    check_sort_nested([], [])
    check_sort_nested([[4, 1, 7], [], [8], [0, 5]],
                      [[0, 1, 4], [], [5], [7, 8]])
    check_sort_nested([[1, 8, [2]]], [[1, 2, [8]]])
    check_sort_nested([[[1]]],
                      [[[1]]])


def equal_nested(a: int | NestedList, b: int | NestedList) -> bool:
    if isinstance(a, int) or isinstance(b, int):
        return isinstance(a, int) and isinstance(b, int) and a == b

    if len(a) != len(b):
        return False

    for i in range(len(a)):
        if not equal_nested(a[i], b[i]):
            return False

    return True


def check_sort_nested(original: 'NestedList', expected: 'NestedList') -> None:
    sort_nested(original)
    assert equal_nested(original, expected)


if __name__ == '__main__':
    main()
