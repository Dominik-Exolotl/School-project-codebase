#!/usr/bin/env python3

# Povolené knihovny: typing, math

from typing import List, Optional, TextIO
from math import ceil

# IB002 Domácí úloha 7
#
# V tomto úkolu budeme pracovat s binárními stromy, kterým budeme říkat
# „levé minimové stromy“. Levé minimové stromy mají následující vlastnosti:
#
# * všechny listy levého minimového stromu jsou ve stejné hloubce;
# * levý minimový strom je zarovnaný doleva, což znamená, že:
#    a) pokud má některý uzel jen jednoho potomka, pak je to levý potomek;
#    b) pokud má některý uzel oba potomky, pak ten levý je kořenem perfektního
#       stromu (tj. úplného stromu se zaplněným posledním patrem);
# * klíče vnitřních uzlů jsou minima jejich podstromů
#   (skutečné hodnoty jsou tedy uloženy pouze v listech).
#
# Příklady levých minimových stromů:
#
#           1
#         /   \
#        2     1
#       / \   /
#      2   3 1
#
#         1
#      /     \
#     1       3
#    / \     /
#   2   1   3
#   ∧   ∧   ∧
#  2 3 1 4 3 5
#
# Příklady binárních stromů, které nejsou levými minimovými stromy:
#
#           1
#         /   \
#        2     1
#       / \
#      2   3
#  (porušuje první podmínku)
#
#           1
#         /   \
#        2     1
#       / \     \
#      2   3     1
#  (porušuje odrážku a) z druhé podmínky)
#
#           1
#         /   \
#        2     1
#       /     /
#      2     1
#  (porušuje odrážku b) z druhé podmínky)
#
#           1
#         /   \
#        2     0
#       / \   /
#      2   3 1
#  (porušuje třetí podmínku)
#
# Do následujících definic tříd nijak nezasahujte.
# Pro vykreslování stromů máte na konci tohoto souboru k dispozici
# funkci draw_tree.


class Node:
    """Třída Node reprezentuje uzel binárního stromu.

    Atributy:
        key     klíč uzlu
        left    odkaz na levý potomek uzlu nebo ‹None›
        right   odkaz na pravý potomek uzlu nebo ‹None›
    """
    __slots__ = "key", "left", "right"

    def __init__(self, key: int,
                 left: Optional['Node'] = None,
                 right: Optional['Node'] = None):
        self.key = key
        self.left = left
        self.right = right


class BinTree:
    """Třída BinTree reprezentuje binární strom.

    Atributy:
        root    odkaz na kořenový uzel stromu nebo ‹None›
    """
    __slots__ = "root"

    def __init__(self, root: Optional[Node] = None):
        self.root = root


# Část 1.
# Implementujte funkci build_min_tree, která vybuduje levý minimový strom
# se zadanými hodnotami v listech. Strom musí být co nejnižší.

def build_min_tree(leaves: List[int]) -> BinTree:
    """
    vstup: ‹leaves› – pole celých čísel
    výstup: korektní levý minimový strom, který má co nejmenší výšku
            a v listech obsahuje hodnoty z pole ‹leaves› ve stejném pořadí
            zleva doprava; funkce nijak nemodifikuje zadaný vstup
    časová složitost: O(n), kde n je délka pole ‹leaves›

    Příklad: Pro vstupy [2, 3, 1] a [2, 3, 1, 4, 3, 5] mají odpovídajícími
    výstupy být stromy uvedené výše.
    """
    if leaves == []:
        return BinTree()
    node_list: List[Node] = []
    for value in leaves:
        node_list.append(Node(value))
    return BinTree(build_min_tree_rec(node_list)[0])


def build_min_tree_rec(bottom_layer: List[Node]) -> List[Node]:
    top_layer: List[Node] = []
    for i in range(0, ceil(len(bottom_layer) / 2)):
        top_layer.append(Node(0))
        top_layer[i].left = bottom_layer[i * 2]
        if i * 2 + 1 >= len(bottom_layer):
            top_layer[i].key = top_layer[i].left.key
        else:
            top_layer[i].right = bottom_layer[i * 2 + 1]
            if top_layer[i].left.key >= top_layer[i].right.key:
                top_layer[i].key = top_layer[i].right.key
            else:
                top_layer[i].key = top_layer[i].left.key
    if len(top_layer) != 1:
        return build_min_tree_rec(top_layer)
    return top_layer


# Část 2.
# Implementujte následující tři predikáty, které reprezentují výše uvedené tři
# podmínky levého minimového stromu. Každá predikát má jako vstupní podmínku
# platnost předchozích predikátů. Predikáty nemodifikují vstupní stromy.

def check_leaf_depth(tree: BinTree) -> bool:
    """
    vstup: ‹tree› – binární strom
    výstup: ‹True›, pokud mají všechny listy stromu stejnou hloubku;
            ‹False› jinak
    časová složitost: O(n), kde ‹n› je počet uzlů stromu
    extra prostorová složitost: O(h), kde ‹h› je výška stromu
        (Do extra prostorové složitost nepočítáme velikost vstupu, ale
         počítáme do ní zásobník rekurze.)
    """
    return (check_leaf_depth_rec(tree.root, 0) != -1)


def check_leaf_depth_rec(node: Node, depth: int) -> int:
    if node.left is None and node.right is None:
        return depth
    else:
        if node.left is None:
            return check_leaf_depth_rec(node.right, depth + 1)
        left_depth = check_leaf_depth_rec(node.left, depth + 1)
        if node.right is None:
            return left_depth
        right_depth = check_leaf_depth_rec(node.right, depth + 1)
        if left_depth != right_depth:
            return -1
        else:
            return left_depth


def check_left_align(tree: BinTree) -> bool:
    """
    vstup: ‹tree› – binární strom, jehož všechny listy mají stejnou hloubku
                    (tj. předpokládáme, že platí ‹check_leaf_depth(tree)›)
    výstup: ‹True›, pokud je strom zarovnaný doleva (dle popisu nahoře);
            ‹False› jinak
    časová složitost: O(n), kde ‹n› je počet uzlů stromu
    extra prostorová složitost: O(h), kde ‹h› je výška stromu
        (Do extra prostorové složitost nepočítáme velikost vstupu, ale
         počítáme do ní zásobník rekurze.)
    """
    return (check_left_align_rec(tree.root, 0, False) != -1)


def check_left_align_rec(node: Node, depth: int, left: bool) -> int:
    if node.left is None:
        if node.right is not None:
            return -1
        else:
            return depth
    else:
        left_depth = check_left_align_rec(node.left, depth + 1, True)
        sendable_left = check_left_align_rec(node.left, depth + 1, left)
        if left_depth == -1:
            return -1
        if node.right is not None:
            right_depth = check_left_align_rec(node.right, depth + 1, False)
            if left_depth == -1 or right_depth == -1:
                return -1
            if left_depth < right_depth:
                return -1
            else:
                sendable_right = check_left_align_rec(node.right, depth + 1, left)
                return sendable_right if left else sendable_left
        else:
            return sendable_left if not left else depth


def check_min(tree: BinTree) -> bool:
    """
    vstup: ‹tree› – binární strom, jehož všechny listy mají stejnou hloubku
                    a který je doleva zarovnaný dle podmínek nahoře
                    (tj. předpokládáme, že platí ‹check_leaf_depth(tree)›
                     i ‹check_left_align(tree)›)
    výstup: ‹True›, pokud je klíčem každého vnitřního uzlu minimum
                    jeho podstromu;
            ‹False› jinak
    časová složitost: O(n), kde ‹n› je počet uzlů stromu
    extra prostorová složitost: O(h), kde ‹h› je výška stromu
        (Do extra prostorové složitost nepočítáme velikost vstupu, ale
         počítáme do ní zásobník rekurze.)
    """
    return check_min_rec(tree.root)


def check_min_rec(node: Node) -> bool:
    if node.left is None:
        return True
    if node.right is None:
        return node.key == node.left.key and check_min_rec(node.left)
    min = node.left.key if node.left.key < node.right.key else node.right.key
    return node.key == min\
        and check_min_rec(node.left)\
        and check_min_rec(node.right)


# Následující funkci můžete použít pro vykreslení stromu při vlastním
# testování. Použití: draw_tree(strom, název souboru).
# Výstupem je soubor ve formátu GraphViz.

def draw_tree(tree: BinTree, filename: str) -> None:
    with open(filename, 'w') as file:
        file.write("digraph BinTree {\n"
                   "node [color=lightblue2, style=filled]\n")
        if tree.root is not None:
            draw_node(tree.root, file)
        file.write("}\n")


def draw_node(node: Node, file: TextIO) -> None:
    file.write(f'"{id(node)}" [label="{node.key}"]\n')
    for child, side in (node.left, 'L'), (node.right, 'R'):
        if child is None:
            nil = f"{side}{id(node)}"
            file.write(f'"{nil}" [label="", color=white]\n'
                       f'"{id(node)}" -> "{nil}"\n')
        else:
            file.write(f'"{id(node)}" -> "{id(child)}"\n')
            draw_node(child, file)


"""
def main():
    example = build_min_tree([1])
    example = build_min_tree([])
    example = build_min_tree([2, 3, 1])
    print(example.root.right.left.key)
    assert check_left_align(example) == True

    example = build_min_tree([2, 3, 1, 4, 3, 5])
    print(example.root.right.left.right.key)
    assert check_left_align(example) == True

    example = build_min_tree([2, 3, 1, 4, 3, 5])
    example.root.left.left.left.left = Node(1)
    print(check_left_align(example))
    example.root.left.left = None
    print(check_left_align(example))

    example = build_min_tree([2, 3, 1, 4, 3, 5])
    example.root.left.right = Node(1)
    print(check_left_align(example))
    example.root.right.right = Node(4)
    draw_tree(build_min_tree([2, 3, 1]), "test.txt")
    print(check_left_align(example), "\n")

    example = build_min_tree([2, 1])
    example.root.left.left = Node(2)
    example.root.right.left = Node(1)
    print(check_left_align(example), "\n")

    example = BinTree(Node(0, Node(0, Node(0, None, Node(0)))))
    print(check_left_align(example), "\n")

    example = build_min_tree([0, 0, 0, 0, 0])
    example.root.left.right.right = None
    draw_tree(example, "test.txt")
    print(check_left_align(example))

    example = BinTree(Node(0, Node(0, Node(0, Node(0, Node(0))))))
    print(check_left_align(example))

if __name__ == '__main__':
    main()
"""