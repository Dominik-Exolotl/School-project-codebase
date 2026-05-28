#!/usr/bin/env python3

# Povolené knihovny: typing, math, fractions

from typing import Optional, TextIO, Tuple, List

# IB002 Domácí úloha 9
#
# V tomto úkolu budeme pracovat s binárními vyhledávacími stromy, jejichž
# uzly si budou pamatovat velikost (počet uzlů) svých podstromů.
# Dále zde budeme používat následující pojem vyváženosti:
# Řekneme, že uzel ‹u› je k-vyvážený (pro číslo k mezi 1/2 a 1 včetně),
# pokud pro oba jeho potomky platí, že velikost jejich podstromů je nejvýše
# k-násobkem velikosti podstromu uzlu ‹u›.
# O celém stromu řekneme, že je k-vyvážený, pokud jsou všechny jeho uzly
# k-vyvážené.
#
#
# Příklady:
#         3
#        /
#       2
#      /
#     1
#
# Tento strom není 3/5-vyvážený (kořen stromu není 3/5-vyvážený, protože
# podstrom jeho levého potomka má dva uzly, zatímco celý strom má tři uzly
# a 2 > 3/5 · 3), a tedy není ani 1/2-vyvážený. Je ovšem 2/3-vyvážený.
#
#        4
#       / \
#      2   5
#     / \
#    1   3
#
# Tento strom je 2/3-vyvážený i 3/5-vyvážený, ale není 1/2-vyvážený (opět je
# problém v kořeni stromu; podstrom jeho levého potomka má tři uzly, zatímco
# celý strom má pět uzlů a 3 > 1/2 · 5).
#
#        4
#      /   \
#     2     6
#    / \   / \
#   1   3 5   7
#
# Tento strom je 1/2-vyvážený (a tedy je i k-vyvážený pro každé k > 1/2).
#
#        4
#       / \
#      3   6
#     /   / \
#    2   5   8
#   /       / \
#  1       7   9
#
# Tento strom není 3/5-vyvážený (problém je v uzlu s klíčem 3), ale je
# 2/3-vyvážený.
#
#         4
#       /   \
#      2     6
#     / \   / \
#    1   3 5   8
#   /         / \
#  0         7   9
#
# Tento strom je 3/5-vyvážený, ale není 1/2-vyvážený (problém je v uzlu
# s klíčem 6).
#
# Všechny stromy, které zde budeme uvažovat, budou mít unikátní klíče
# (tj. nestane se, že by ve stromě existovaly dva uzly se stejným klíčem).
#
# Do následujících definic tříd nijak nezasahujte.
# Pro vykreslování stromů máte na konci tohoto souboru k dispozici
# funkci draw_tree.


class Node:
    """Třída Node reprezentuje uzel binárního vyhledávacího stromu.

    Atributy:
        key     klíč uzlu
        left    odkaz na levý potomek uzlu nebo ‹None›
        right   odkaz na pravý potomek uzlu nebo ‹None›
        parent  odkaz na rodiče uzlu nebo ‹None›
        size    velikost (počet uzlů) podstromu tohoto uzlu
    """
    __slots__ = "key", "left", "right", "parent", "size"

    def __init__(self, key: int,
                 left: Optional['Node'] = None,
                 right: Optional['Node'] = None,
                 parent: Optional['Node'] = None):
        self.key = key
        self.left = left
        self.right = right
        self.parent = parent
        self.size = 1


class BSTree:
    """Třída BSTree reprezentuje binární vyhledávací strom.

    Atributy:
        root    odkaz na kořenový uzel stromu nebo ‹None›
    """
    __slots__ = "root"

    def __init__(self, root: Optional[Node] = None):
        self.root = root


# Část 1.
# Implementuje predikát check_size ověřující podmínku, že hodnota atributu
# ‹size› je ve všech uzlech stromu správná, a predikát check_3_5_balanced
# ověřující podmínku, že zadaný strom je 3/5-vyvážený.
# Predikáty nemodifikují vstupní stromy.

def check_size(tree: BSTree) -> bool:
    """
    vstup: ‹tree› – binární vyhledávací strom
                    (nemusí být vyvážený, nemusí mít správné atributy ‹size›)
    výstup: ‹True›, pokud jsou všechny atributy ‹size› správné, tj.
                    odpovídají počtu uzlů v podstromě (včetně uzlu samotného)
            ‹False› jinak
    časová složitost: O(n), kde ‹n› je počet uzlů stromu
    extra prostorová složitost: O(h), kde ‹h› je výška stromu
        (Do extra prostorové složitost nepočítáme velikost vstupu, ale
         počítáme do ní zásobník rekurze.)
    """
    return check_size_rec(tree.root)[0]


def check_size_rec(node: Optional[Node]) -> Tuple[bool, int]:
    if node is None:
        return True, 0
    left_bool, left_size = check_size_rec(node.left)
    right_bool, right_size = check_size_rec(node.right)
    cur_size = 1 + left_size + right_size
    if not (left_bool and right_bool):
        return False, 0
    else:
        return node.size == cur_size, cur_size


def check_3_5_balanced(tree: BSTree) -> bool:
    """
    vstup: ‹tree› – binární vyhledávací strom se správnými atributy ‹size›
    výstup: ‹True›, jestliže je zadaný strom 3/5-vyvážený
            ‹False› jinak
    časová složitost: O(n), kde ‹n› je počet uzlů stromu
    extra prostorová složitost: O(h), kde ‹h› je výška stromu
        (Do extra prostorové složitost nepočítáme velikost vstupu, ale
         počítáme do ní zásobník rekurze.)
    """
    return check_x_balanced_rec(tree.root, (3/5))


def check_x_balanced_rec(node: Optional[Node], coef: float) -> bool:
    if node is None:
        return True
    left_bool = check_x_balanced_rec(node.left, (3/5))
    left_size = 0 if node.left is None else node.left.size
    right_bool = check_x_balanced_rec(node.right, (3/5))
    right_size = 0 if node.right is None else node.right.size
    if not (left_bool and right_bool):
        return False
    else:
        return (coef * node.size >= left_size) and\
               (coef * node.size >= right_size)


# Část 2.
# Implementujte funkci pro vkládání nového klíče do stromu (pokud už klíč
# ve stromě existuje, nic se nevloží). Pokud se vložením klíče poruší
# 3/5-vyváženost stromu, funkce vrátí odkaz na problémový uzel.

def insert(tree: BSTree, key: int) -> Optional[Node]:
    r"""
    vstup: ‹tree› – 3/5-vyvážený binární vyhledávací strom
                    se správnými atributy ‹size›
           ‹key› – celé číslo
    výstup: Funkce vloží klíč do stromu podle pravidel binárního vyhledávacího
            stromu; pokud už klíč ve stromě existuje, nevloží nic.
            (Nezapomeňte na správné nastavení atributu ‹parent›.)
            Funkce dále upraví atributy ‹size› v uzlech tak, aby byly korektní.
            Pokud se neporušila vlastnost 3/5-vyváženosti, funkce vrátí ‹None›;
            v opačném případě funkce vrátí odkaz na uzel, který není
            3/5-vyvážený. Je-li takových uzlů více, funkce vrátí odkaz na ten,
            který je ve stromě nejvýše (tj. nejblíže ke kořeni).
    časová složitost: O(log n), kde ‹n› je počet uzlů stromu

    Příklady:  (v závorce je hodnota atributu size)

    strom:  3(2)   a klíč 1
           /
         2(1)
    po vložení bude stav stromu:
            3(3)
           /
         2(2)
         /
        1(1)
    a funkce vrátí odkaz na kořen stromu.

    strom:      4(7)        a klíč 1
               /    \
             3(2)   6(4)
             /      /  \
            2(1)  5(1) 8(2)
                       /
                    7(1)
    po vložení bude stav stromu:
                4(8)
               /    \
             3(3)   6(4)
             /      /  \
            2(2)  5(1) 8(2)
           /           /
         1(1)       7(1)
    a funkce vrátí odkaz na uzel s klíčem 3.

    strom:     4(7)      a klíč 0
             /      \
          2(3)      6(3)
          / \       / \
       1(1) 3(1) 5(1) 7(1)
    po vložení bude stav stromu:
               4(8)
             /      \
          2(4)      6(3)
          / \       / \
       1(2) 3(1) 5(1) 7(1)
       /
      0(1)
    a funkce vrátí ‹None›.
    """
    new_node = Node(key)
    new_node.size = 1
    if tree.root is None:
        tree.root = new_node
        return None
    return insert_rec(tree.root, new_node, (3/5))


def insert_rec(node: Node, new_node: Node, coef: float) -> Optional[Node]:
    retval = None
    if new_node.key == node.key:
        return None
    if new_node.key < node.key:
        if node.left is None:
            node.left = new_node
            new_node.parent = node
        else:
            retval = insert_rec(node.left, new_node, coef)
    else:
        if node.right is None:
            node.right = new_node
            new_node.parent = node
        else:
            retval = insert_rec(node.right, new_node, coef)
    if new_node.parent is not None:
        node.size += 1
    if (coef * node.size < (node.left.size
                            if node.left is not None
                            else 0)) or\
        (coef * node.size < (node.right.size
                             if node.right is not None
                             else 0)):
        retval = node
    return retval


# Část 3.
# Implementuje funkci rebalance, která přebuduje podstrom zadaného uzlu tak,
# aby byl 1/2-vyvážený.
#
# Nápověda: Pomůže Vám, když si nejprve pomocí inorder průchodu vyrobíte
# seznam všech uzlů zadaného podstromu seřazený podle klíčů.

def rebalance(tree: BSTree, node: Node) -> None:
    r"""
    vstup: ‹tree› – binární vyhledávací strom se správnými atributy ‹size›
                    (nemusí být vyvážený)
           ‹node› – uzel patřící do stromu ‹tree›
    výstup: Funkce reorganizuje podstrom uzlu ‹node› (včetně tohoto uzlu)
            tak, aby byl 1/2-vyvážený; výsledný podstrom pak zavěsí na původní
            místo uzlu ‹node›. Samozřejmě je třeba zachovat vlastnost binárního
            vyhledávacího stromu a případně upravit atributy ‹size›.
            Při reorganizaci neměňte klíče uzlů ani nevytvářejte nové uzly;
            pouze přeskládejte existující.
            (Nezapomeňte na atributy ‹parent›.)
    časová složitost: O(m), kde ‹m› je velikost podstromu uzlu ‹node›

    Příklad:  (v závorce je hodnota atributu size)
                4(9)
               /    \
             3(3)   6(5)
             /      /  \
            2(2)  5(1) 8(3)
           /           / \
         1(1)       7(1)  9(1)
    po zavolání rebalance na uzlu s klíčem 3:
                  4(9)
                /      \
             2(3)       6(5)
             /  \      /   \
           1(1) 3(1) 5(1)  8(3)
                           /  \
                        7(1)  9(1)
    po dalším zavolání rebalance na uzlu s klíčem 6:
    (zde je více možností výsledku, tohle je jeden z možných)
                  4(9)
                /      \
             2(3)       7(5)
             /  \      /   \
           1(1) 3(1) 6(2)  8(2)
                     /       \
                   5(1)     9(1)
    po dalším zavolání rebalance na uzlu s klíčem 4:
    (opět je více možností výsledku, tohle je jeden z možných)
                  5(9)
                /      \
             2(4)       7(4)
             /  \      /   \
           1(1) 3(2) 6(1)  8(2)
                  \          \
                 4(1)         9(1)
    """
    inorder_bst = inorder(node, [])
    parent = node.parent
    new_son = construct_inorder_indexed(inorder_bst, 0, len(inorder_bst))
    if parent is not None:
        if new_son.key > parent.key:
            parent.right = new_son
        else:
            parent.left = new_son
        new_son.parent = parent
    else:
        new_son.parent = None
        tree.root = new_son

"""
def construct_inorder(inorder_bst: List[Node]) -> Node:
    if len(inorder_bst) == 0:
        return None
    
    if len(inorder_bst) == 1:
        inorder_bst[0].left = None
        inorder_bst[0].right = None
        inorder_bst[0].size = 1
        return inorder_bst[0]
    
    mid = len(inorder_bst) // 2

    inorder_bst[mid].left = construct_inorder(inorder_bst[0:mid])
    if inorder_bst[mid].left is not None:
        inorder_bst[mid].left.parent = inorder_bst[mid]

    inorder_bst[mid].right = \
        construct_inorder(inorder_bst[mid+1:len(inorder_bst)])
    if inorder_bst[mid].right is not None:
        inorder_bst[mid].right.parent = inorder_bst[mid]
    inorder_bst[mid].size = len(inorder_bst)
    return inorder_bst[mid]
"""

def construct_inorder_indexed(inorder_bst: List[Node],
                              index1: int, index2: int) -> Node:

    # print([node.key for node in inorder_bst[index1:index2]])

    mid = ((index2 - index1) // 2) + index1

    if index1 != mid:
        inorder_bst[mid].left = construct_inorder_indexed(inorder_bst, index1, mid)
        inorder_bst[mid].left.parent = inorder_bst[mid]
    else:
        inorder_bst[mid].left = None

    if index2 != mid + 1:
        inorder_bst[mid].right = \
            construct_inorder_indexed(inorder_bst, mid + 1, index2)
        inorder_bst[mid].right.parent = inorder_bst[mid]
    else:
        inorder_bst[mid].right = None

    inorder_bst[mid].size = index2 - index1
    return inorder_bst[mid]


def inorder(node: Optional[Node], inorder_bst: List[Node]) -> List[Node]:
    if node.left is not None:
        inorder(node.left, inorder_bst)
    inorder_bst.append(node)
    if node.right is not None:
        inorder(node.right, inorder_bst)
    return inorder_bst


# Následující funkci můžete použít pro vykreslení stromu při vlastním
# testování. Použití: draw_tree(strom, název souboru).
# Výstupem je soubor ve formátu GraphViz.

def draw_tree(tree: BSTree, filename: str) -> None:
    with open(filename, 'w') as file:
        file.write("digraph BinTree {\n"
                   "node [color=lightblue2, style=filled]\n")
        if tree.root is not None:
            draw_node(tree.root, file)
        file.write("}\n")


def draw_node(node: Node, file: TextIO) -> None:
    file.write(f'"{id(node)}" [label="{node.key}\\n(size={node.size})"]\n')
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
    example = BSTree(Node(5))
    example.root.size = 2
    assert (check_size(example)) == False

    example_a = Node(3)
    example_b = Node(2)
    example_c = Node(1)
    example_a.left = example_b
    example_b.left = example_c
    example_b.parent = example_a
    example_c.parent = example_b
    example_a.size = 3
    example_b.size = 2
    example_c.size = 1
    example = BSTree(example_a)
    #draw_tree(example, "test.txt")
    assert (check_3_5_balanced(example)) == False
    example_b.size = 3
    assert (check_size(example)) == False

    example_a = Node(4)
    example_b = Node(2)
    example_c = Node(4)
    example_d = Node(2)
    example_e = Node(4)
    example_a.left = example_b
    example_a.right = example_c
    example_b.left = example_d
    example_b.right= example_e
    example_a.size = 5
    example_b.size = 3
    example_c.size, example_d.size, example_e.size = 1, 1, 1
    example_b.parent, example_c.parent = example_a, example_a
    example_d.parent, example_e.parent = example_b, example_b
    example = BSTree(example_a)
    assert (check_3_5_balanced(example)) == True
    assert (check_size(example)) == True

    example_c.key = 6
    example_c.size = 3
    example_f = Node(5, None, None, example_c)
    example_f.size = 1
    example_c.left = example_f
    example_g = Node(7, None, None, example_c)
    example_g.size = 1
    example_c.right = example_g
    example_a.size = 7
    assert check_size(example) == True
    assert (check_3_5_balanced(example)) == True

    example.root.left.right = None
    example_a.size -= 1
    example_b.key = 3
    example_b.size -= 1
    example_g.key = 8
    draw_tree(example, "test.txt")
    print(insert(example, 7))
    draw_tree(example, "test.txt")

    print(insert(example, 1))
    draw_tree(example, "test.gv")
    print([node.key for node in inorder(example.root, [])])
    #rebalance(example, example_b)

    print(insert(example, 1))

    example_of_indexed = BSTree(construct_inorder_indexed(
        [Node(num) for num in [1,2,3,4,5,6,7,8,9]],
        0,
        len([Node(num) for num in [1,2,3,4,5,6,7,8,9]])))
    draw_tree(example_of_indexed, "Test_indexed_constuction.txt")
    draw_tree(example, "test.gv")
    example.root.left.left.left = None
    example.root.size -= 1
    example.root.left.size -= 1
    example.root.left.left.size -= 1

    print("Insert 9: ", insert(example, 9).key)
    #draw_tree(example, "test.txt")
    # tree is in the state from sanity tests
    print(check_3_5_balanced(example))
    rebalance(example, example_b)
    print(example.root.parent)
    draw_tree(example, "test.gv")

    rebalance(example, example.root.right)
    print(example.root.parent)
    draw_tree(example, "test.txt")

    rebalance(example, example.root)
    print(example.root.parent)
    draw_tree(example, "test.gv")


if __name__ == '__main__':
    main()
"""
