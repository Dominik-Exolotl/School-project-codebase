from ib111 import week_11  # noqa


# Napište predikát, jehož hodnota bude ‹True› pokud lze požadované slovo
# ‹wanted› utvořit z iniciálního slova ‹initial› pomocí přepisovacích pravidel
# ‹rules› a ‹False› jinak. Slova vytváříme tak, že kterékoli písmeno z již
# vytvořených slov nacházející se mezi klíči slovníku pravidel ‹rules›
# můžeme nahradit za kterékoli písmeno z příslušné hodnoty. (Pro zjednodušení
# možnost zacyklení procesu vytváření slov nemusíte vůbec řešit.)

def is_creatable(wanted: str, initial: str,
                 rules: dict[str, list[str]]) -> bool:
    return is_creatable_rec(wanted, initial, rules, set())


def is_creatable_rec(wanted: str, initial: str, rules: dict[str, list[str]],
                     tried: set[str]) -> bool:
    if len(wanted) != len(initial) or initial in tried:
        return False
    if wanted == initial:
        return True
    tried.add(initial)
    go_through = []
    for char in initial:
        for replace in rules.get(char, []):
            next = generate_word(initial, char, replace, [''])
            next.pop()
            go_through.extend(next)
    for new in go_through:
        retval = is_creatable(wanted, new, rules)
        if retval:
            return retval
    return False


def generate_word(og: str, rule_for: str, rule_to: str, ans: list[str]
                  ) -> list[str]:
    for char in og:
        for i, new in enumerate(ans.copy()):
            if char == rule_for:
                ans.append(new + char)
            ans[i] = new + (rule_to if char == rule_for else char)
    return ans


def main() -> None:
    assert is_creatable("abc", "abc", {})
    assert not is_creatable("bc", "abc", {})
    assert is_creatable("abc", "abc", {"a": ["c", "d"]})
    assert not is_creatable("bbc", "abc", {"a": ["c", "d"]})
    assert is_creatable("aec", "abc",
                        {"a": ["e", "f"], "b": ["a", "f"]})
    assert is_creatable("fec", "abc",
                        {"a": ["e", "f"], "b": ["a", "f"]})
    assert is_creatable("bbb", "aaa", {"a": ["c"], "c": ["b"]})
    assert is_creatable("bcb", "aaa", {"a": ["c"], "c": ["b"]})
    assert is_creatable("ccc", "aaa", {"a": ["c"], "c": ["b"]})
    assert is_creatable("abcd", "aaaa",
                        {"a": ["b", "c", "d", "e"], "c": ["b"]})
    assert is_creatable("a", "a", {"a": ["b", "c"]})
    assert not is_creatable("aa", "bb",
                            {"b": ["c", "d", "e", "f"],
                             "c": ["d", "e", "f"],
                             "d": ["e", "f"],
                             "e": ["f"]})
    assert is_creatable("fd", "bc",
                        {"b": ["c", "d", "e"],
                         "c": ["d"],
                         "d": ["f"],
                         "e": ["f"]})


if __name__ == '__main__':
    main()
