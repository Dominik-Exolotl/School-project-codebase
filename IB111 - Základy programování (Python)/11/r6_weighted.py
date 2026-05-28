from ib111 import week_11  # noqa


# Napište čistou funkci, která vrátí množinu všech slov, tvořených
# znaky ‹{"0", "1", "2"}› s danou délkou ‹length› a váhou ‹weight›.
# Váhou myslíme počet nenulových číslic v daném slově.

# basically use my e_nonogram solution:
#   ans is a list of tuples[int, str], where int is the weighted_sum
#   if the required weight cannot be reached with the remaining length,
#   cur is not appended to next, the same for those that are over the limit
def weighted_words(length: int, weight: int) -> set[str]:
    words = [("", 0)]
    for _ in range(length):
        print(words)
        cur_words: list[tuple[str, int]] = []
        for word, cur_weight in words:
            for char in ["0", "1", "2"]:
                if cur_weight > weight:
                    continue
                cur_words.append((word + char, cur_weight))
                if char == "0":
                    cur_weight += 1
        words = cur_words

    ans = set()
    for word, cur_weight in words:
        if cur_weight == weight:
            ans.add(word)
    return ans




def main() -> None:
    assert weighted_words(1, 2) == set()
    assert weighted_words(0, 0) == {""}
    assert weighted_words(2, 2) == {"11", "12", "21", "22"}
    assert weighted_words(3, 1) == {"001", "002", "010", "020", "100", "200"}


if __name__ == '__main__':
    main()
