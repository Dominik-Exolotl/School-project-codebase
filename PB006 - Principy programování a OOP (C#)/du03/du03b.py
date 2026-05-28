from typing import Generator, Optional, Tuple
from enum import Enum, auto

class Action(Enum):
    COOPERATE = auto()
    CHEAT = auto()

Strategy = Generator[Action, Optional[Action], None]

def cooperative() -> Strategy:
    while True:
        yield Action.COOPERATE

def cheater() -> Strategy:
    while True:
        yield Action.CHEAT

def copycat() -> Strategy:
    received = yield Action.COOPERATE
    while True:
        received = yield received

def detective() -> Strategy:
    cheat = False
    for action in [Action.COOPERATE, Action.CHEAT, Action.COOPERATE, Action.COOPERATE]:
        received = yield action
        cheat = cheat or received == Action.CHEAT
    while True:
        received = yield received if cheat else Action.CHEAT

def game(strategy1: Strategy, strategy2: Strategy, rounds: int) -> Tuple[int, int]:
    score1, score2 = 0, 0
    tmp1, tmp2 = None, None
    for _ in range(rounds):
        choice1 = strategy1.send(tmp2)
        choice2 = strategy2.send(tmp1)
        tmp1, tmp2 = choice1, choice2
        if choice1 == choice2 == Action.COOPERATE:
            score1, score2 = score1 + 2, score2 + 2
        elif choice1 != choice2:
            if choice1 == Action.CHEAT:
                score1, score2 = score1 + 3, score2 - 1
            else:
                score1, score2 = score1 - 1, score2 + 3
    return score1, score2

if __name__ == "__main__":
    print(game(cooperative(), cheater(), 10))
    print(game(copycat(), cheater(), 10))
    print(game(copycat(), cooperative(), 10))
    print(game(cooperative(), detective(), 10))
    print(game(cheater(), detective(), 10))
