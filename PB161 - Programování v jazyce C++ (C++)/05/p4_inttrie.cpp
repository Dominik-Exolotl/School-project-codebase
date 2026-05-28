#include <vector>
#include <cassert>
#include <memory>
#include <iostream>

/* V tomto cvičení rozšíříme binární trie z ‹p2› – místo
 * posloupnosti bitů budeme za klíče brát posloupnosti celých čísel
 * typu ‹int›. Vylepšíme také rozhraní – místo ruční správy uzlů
 * poskytneme přímo operaci vložení zadaného klíče.
 *
 * Množiny budeme nadále kódovat do binárního stromu:
 *
 *  • levý potomek uzlu rozšiřuje reprezentovaný klíč o jedno celé
 *    číslo (podobně jako tomu bylo u binární trie) – toto číslo je
 *    tedy součástí levé hrany,
 *  • pravý „potomek“ uzlu je ve skutečnosti jeho sourozenec, a
 *    hrana není nijak označená (přechodem doprava se klíč nemění),
 *  • řetěz pravých potomků tvoří de-facto zřetězený seznam, který
 *    budeme udržovat seřazený podle hodnot na odpovídajících
 *    «levých» hranách.
 *
 *
 * Příklad: na obrázku je znázorněná trie s klíči [3, 1], [3, 13,
 * 7], [3, 15], [5, 2], [5, 5], [37]. Levý potomek je pod svým
 * rodičem, pravý je od něj napravo.
 *
 *   ●────────────────▶●─────────────▶●
 *   │                 │              │
 *   │ 3               │ 5            │ 37
 *   ▼                 ▼              ▼
 *   ●────▶●────▶●     ●─────▶●       ●
 *   │     │     │     │      │
 *   │ 1   │ 13  │ 15  │ 2    │ 5
 *   ▼     ▼     ▼     ▼      ▼
 *   ●     ●     ●     ●      ●
 *         │
 *         │ 7
 *         ▼
 *         ●
 *
 * Můžete si představit takto reprezentovanou trie jako ⟦2³²⟧-ární,
 * které by bylo zcela jistě nepraktické přímo implementovat. Proto
 * reprezentujeme virtuální uzly pomyslného ⟦2³²⟧-árního stromu jako
 * zřetězené seznamy pravých potomků ve fyzicky binárním stromě. */

using key = std::vector< int >;
struct trie_node{
    int val;
    std::unique_ptr<trie_node> left = nullptr;
    std::unique_ptr<trie_node> right = nullptr;

    trie_node(int value) : val(value) {};
};

/* Rozhraní typu ‹trie› je velmi jednoduché: má metodu ‹add›, která
 * přidá klíč a metodu ‹has›, která rozhodne, je-li daný klíč
 * přítomen. Obě jako parametr přijmou hodnotu typu ‹key›. Prefixy
 * vložených klíčů nepovažujeme za přítomné. */

struct trie{
    std::unique_ptr<trie_node> trie_root = nullptr;

    void add(key int_key) {
        // mělo řadit
        trie_node* cur = trie_root.get();
        for (size_t key_idx = 0; key_idx < int_key.size(); key_idx++){
            trie_node* last = cur;
            while (cur != nullptr && cur->val != int_key[key_idx]){
                last = cur;
                cur = cur->right.get();
            }
            if (cur == nullptr){
                if (trie_root == nullptr){
                    trie_root = std::make_unique<trie_node>(int_key[key_idx]);
                    cur = trie_root.get();
                }
                else{
                    last->right = std::make_unique<trie_node>(int_key[key_idx]);
                    cur = last->right.get();
                }
            }
            else if (cur->val == int_key[key_idx] && cur->left != nullptr) {
                cur = cur->left.get();
                continue;
            }
            for (size_t key_idx2 = key_idx + 1; key_idx2 < int_key.size(); key_idx2++){
                cur->left = std::make_unique<trie_node>(int_key[key_idx2]);
                cur = cur->left.get();
            }
            return;
        }
    }

    auto has(key int_key) const{
        trie_node* cur = trie_root.get();
        for (size_t key_idx = 0; key_idx < int_key.size(); key_idx++){
            while (cur != nullptr && cur->val != int_key[key_idx]) {
                cur = cur->right.get();
            }
            if (cur == nullptr) return false;
            if (key_idx < int_key.size() - 1) cur = cur->left.get();
        }
        return !(cur->left);
    }

};

int main()
{
    trie t;
    const trie &ct = t;
    assert( !ct.has( { 1 } ) );

    t.add( { 1 } );;
    assert(  t.has( { 1 } ) );
    assert( !t.has( { 1, 1 } ) );

    /* { 1 } disappears from the trie, since it is a prefix of { 1, 1 } */

    t.add( { 1, 1 } );
    // std::cout << t.trie_root.get()->left.get()->left.get();
    assert(  t.has( { 1, 1 } ) );
    assert( !t.has( { 1 } ) );

    /* add a right sibling to a non-root node */

    t.add( { 1, 2 } );
    assert(  t.has( { 1, 1 } ) );
    assert(  t.has( { 1, 2 } ) );
    assert( !t.has( { 2, 2 } ) );
    assert( !t.has( { 2, 1 } ) );

    /* add a right sibling to the root node */

    t.add( { 2, 1 } );
    assert(  t.has( { 1, 1 } ) );
    assert(  t.has( { 2, 1 } ) );
    assert(  t.has( { 1, 2 } ) );
    assert( !t.has( { 2, 2 } ) );

    /* add a left sibling to a non-root node */

    t.add( { 2, 0, 1 } );
    assert(  t.has( { 1, 1 } ) );
    assert(  t.has( { 2, 0, 1 } ) );
    assert(  t.has( { 2, 1 } ) );
    assert(  t.has( { 1, 2 } ) );

    /* add a left sibling to the root node */

    t.add( { 0, 1 } );
    assert(  t.has( { 1, 1 } ) );
    assert(  t.has( { 2, 1 } ) );
    assert(  t.has( { 1, 2 } ) );
    assert(  t.has( { 0, 1 } ) );
    assert(  t.has( { 2, 0, 1 } ) );

    std::cout << "Done";

    return 0;
}
