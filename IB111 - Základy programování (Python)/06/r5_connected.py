from ib111 import week_06  # noqa


# † Uvažme městskou hromadnou dopravu, která má pojmenované zastávky,
# mezi kterými jezdí (pro nás anonymní) spoje. Spoje mají daný směr:
# není zaručeno, že jede-li spoj z ⟦A⟧ do ⟦B⟧, jede i spoj z ⟦B⟧ do
# ⟦A⟧. Dopravní síť budeme reprezentovat slovníkem, kde klíčem je
# nějaká zastávka ⟦A⟧, a jemu příslušnou hodnotou je seznam
# zastávek, do kterých se lze z ⟦A⟧ dopravit bez dalšího zastavení.

# Napište predikát, který rozhodne, je-li možné dostat se
# z libovolné zastávky na libovolnou jinou zastávku pouze použitím
# spojů ze zadaného slovníku.

def all_connected(stops: dict[str, list[str]]) -> bool:
    # just DFS is not enough
    if len(stops) <= 1:
        return True
    colors: dict[str, tuple(bool, bool)] = {}
    for stop in stops.keys():
        colors[stop] = (False, False)
    next_stops = [list(stops.keys())[0]]
    while next_stops:
        # make a second dict with reversed stop-stop relations, use this cycle
        cur = next_stops.pop()
        for next in stops[cur]:
            visited, explored = colors[next]
            if not visited:
                next_stops.append(next)
                colors[next] = True, explored
        visited, explored = colors[cur]
        colors[cur] = visited, True
    for (visited, _) in colors.values():
        if not visited and not explored:
            return False
    return True
    



def main() -> None:
    assert all_connected({"A": []})
    assert all_connected({"A": ["B", "C"], "B": ["A", "C"], "C": ["A", "B"]})
    assert all_connected({"A": ["B"], "B": ["C"], "C": ["D"], "D": ["A"]})
    assert all_connected({"A": ["B", "C", "D"], "B": ["C"], "C": ["A", "B"],
                          "D": ["C"]})

    assert not all_connected({"A": ["B"], "B": []})
    assert not all_connected({"A": ["B", "C"], "B": ["C"], "C": ["B"]})
    assert not all_connected({"A": ["B", "C"], "B": ["C"], "C": ["B"]})
    assert not all_connected({"A": ["B", "C", "D"], "B": ["C"], "C": ["B"],
                              "D": ["A"]})


if __name__ == '__main__':
    main()
