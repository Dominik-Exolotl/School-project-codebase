from ib111 import week_02  # noqa


# Napište funkci, která zjistí, kolik bude pracovních dnů v roce
# ‹year›, přičemž parametr ‹day_of_week› udává, na který den v týdnu
# v tomto roce padne první leden. Dny v týdnu mají hodnoty 0–6
# počínaje pondělím s hodnotou 0.

# České státní svátky jsou:
#
# │  datum │ svátek                                         │
# ├┄┄┄┄┄┄┄▻┼◅┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄┄│
# │   1.1. │ Den obnovy samostatného českého státu          │
# │      — │ Velký pátek                                    │
# │      — │ Velikonoční pondělí                            │
# │   1.5. │ Svátek práce                                   │
# │   8.5. │ Den vítězství                                  │
# │   5.7. │ Den slovanských věrozvěstů Cyrila a Metoděje   │
# │   6.7. │ Den upálení mistra Jana Husa                   │
# │  28.9. │ Den české státnosti                            │
# │ 28.10. │ Den vzniku samostatného československého státu │
# │ 17.11. │ Den boje za svobodu a demokracii               │
# │ 24.12. │ Štědrý den                                     │
# │ 25.12. │ 1. svátek vánoční                              │
# │ 26.12. │ 2. svátek vánoční                              │

# Přestupné roky: v některých letech se na konec února přidává 29.
# den. Jsou to roky, které jsou dělitelné čtyřmi, s výjimkou těch,
# které jsou zároveň dělitelné 100 a nedělitelné 400.

# Čistou funkci ‹first_day› můžete použít k tomu, abyste zjistili,
# na který den v týdnu padne 1. leden daného roku. Např.
# ‹first_day(2001)› vrátí nulu, protože rok 2001 začínal pondělím.

def first_day(year):
    assert 1601 <= year
    years = year - 1601
    offset = years + years // 4 - years // 100 + years // 400
    return offset % 7


def workdays(year):
    days = 366 if year % 400 == 0 else (365 if year % 100 == 0 else (
        366 if year % 4 == 0 else 365))
    shift = days + first_day(year)
    ans = days - 2
    month = 1
    day = 1
    for rem_days in range(days, 0, -1):
        if is_holiday((shift - rem_days) % 7, month, day):
            ans -= 1
            if (shift - rem_days) % 7 == 5 or (shift - rem_days) % 7 == 6:
                print(days - rem_days, days - ans, "Sat/Sun")
            else:
                print(days - rem_days, days - ans)
        if is_last(rem_days, month, day):
            month += 1
            day = 0
        day += 1
    return ans


def is_holiday(week_day, month, day):
    return week_day == 5 or week_day == 6 or \
            (month == 1 and day == 1) or (month == 5 and day == 1) or \
            (month == 5 and day == 8) or (month == 7 and day == 5) or \
            (month == 7 and day == 6) or (month == 9 and day == 28) or \
            (month == 10 and day == 28) or (month == 11 and day == 17) or \
            (month == 12 and day == 24) or (month == 12 and day == 25) or \
            (month == 12 and day == 26)


def is_last(days, month, day):
    return ((month == 1 or month == 3 or month == 5 or month == 7 or
            month == 8 or month == 10 or month == 12) and day == 31) or \
            ((month == 4 or month == 6 or month == 9 or month == 11)
             and day == 30) or\
            (days + day + 30 == 366 and month == 2 and day == 29) or\
            (days + day + 30 == 365 and month == 2 and day == 28)


def main():
    # assert workdays(2020) == 251
    # assert workdays(2021) == 252
    assert workdays(2016) == 252
    # assert workdays(2004) == 253
    # assert workdays(1993) == 252
    # assert workdays(1991) == 251
    # assert workdays(1990) == 250
    # assert workdays(1900) == 250
    # assert workdays(2000) == 250
    # assert workdays(1996) == 252


if __name__ == "__main__":
    main()
