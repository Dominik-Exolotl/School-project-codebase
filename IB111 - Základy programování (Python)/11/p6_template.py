from ib111 import week_11  # noqa


# Napište čistou funkci, která na základě daného vzoru vytvoří
# množinu všech odpovídajících řetězců. Vzor je tvořený
# alfanumerickými znaky a navíc může obsahovat hranaté závorky –
# znaky ‹[› a ‹]›. Mezi těmito závorkami může stát libovolný počet
# přípustných znaků (krom samotných hranatých závorek) a na daném
# místě se ve výsledném řetězci může nacházet libovolný z těchto
# znaků. Například vzor ‹a[bc]d› reprezentuje řetězce ‹abd› a ‹acd›.

def resolve_template(template: str) -> set[str]:
    cur, opt_num = "", 0
    options: list[list[str]] = []
    for char in template:
        if char == "[":
            options.append([])
            cur += "["
        elif char == "]":
            opt_num += 1
        elif len(options) > opt_num:
            options[opt_num].append(char)
        else:
            cur += char
    return opt_pick_rec(set(), cur.split("["), options, "")


def opt_pick_rec(ans: set[str], split: list[str],
                 options: list[list[str]], cur: str) -> set[str]:
    cur = split.pop() + cur
    if len(options) == 0:
        ans.add(cur)
    else:
        for char in options.pop():
            opt_pick_rec(ans, split.copy(), options.copy(), char + cur)
    return ans


def main() -> None:
    assert resolve_template("[]") == set()
    assert resolve_template("a") == {"a"}
    assert resolve_template("[abc]") == {"a", "b", "c"}
    assert resolve_template("a[bc]d") == {"abd", "acd"}
    assert resolve_template("[Hh]ello, [Ww]orld") \
        == {"Hello, World", "Hello, world", "hello, World", "hello, world"}
    assert resolve_template("[ab]x[cd]y[ef]") \
        == {"axcye", "axcyf", "axdye", "axdyf",
            "bxcye", "bxcyf", "bxdye", "bxdyf"}
    assert resolve_template("[abc]abc[ef]") \
        == {"aabce", "aabcf", "babce", "babcf", "cabce", "cabcf"}
    assert resolve_template("[ab][a][b][c][d]") \
        == {"aabcd", "babcd"}


if __name__ == '__main__':
    main()
