#include <vector>
#include <cassert>
#include <iostream>
#include <memory>

/* Binární trie je «binární» stom, který kóduje množinu bitových
 * řetězců, s rychlým vkládáním a vyhledáváním. Každá hrana kóduje
 * jeden bit. */

/* Klíč chápeme jako sekvenci bitů – každý bit určuje, kterým směrem
 * budeme ve stromě pokračovat (0 = doleva, 1 = doprava). Bitový
 * řetězec budeme chápat jako přítomný v reprezentované množině
 * právě tehdy, kdy přesně popisuje cestu k listu. Pro jednoduchost
 * budeme klíče reprezentovat jako vektor hodnot typu ‹bool›. */

using key = std::vector< bool >;


struct trie_node {
    std::unique_ptr<trie_node> left = nullptr;
    std::unique_ptr<trie_node> right = nullptr;
    // pro obecnost lepší mít array o velikosti 2
};

/* Pro jednoduchost nebudeme programovat klasickou metodu ‹insert›.
 * Místo toho umožníme uživateli přímo vystavět trie pomocí metod
 * ‹root› (zpřístupní kořen trie) a ‹make› (vloží nový uzel:
 * parametry určí rodiče a směr – 0 nebo 1 – ve kterém bude uzel
 * vložen). V obou případech je výsledkem odkaz na uzel, který lze
 * předat metodě ‹make›.
 *
 * Hlavní část úkolu tedy spočívá v implementaci metody ‹has›, která
 * pro daný klíč rozhodne, je-li v množině přítomen. */

struct trie {
    std::unique_ptr<trie_node> trie_root = std::make_unique<trie_node>();

    trie_node& root() { return *trie_root; }

    trie_node& make(trie_node& parent, bool right) {
        auto new_node = std::make_unique<trie_node>();
        trie_node& ref = *new_node;
        if (right) parent.right = std::move(new_node);
        else parent.left = std::move(new_node);
        return ref;
    }

    auto has(const key& check_key) const {
        const trie_node* cur = trie_root.get();
        for (bool bit : check_key) {
            if (!cur) return false;
            cur = bit ? cur->right.get() : cur->left.get();
        }
        return cur && !cur->left && !cur->right;
    }
};

int main()
{
    trie x;

    assert( !x.has( key{ true } ) );
    assert( !x.has( key{ false } ) );

    auto &t = x.make( x.root(), true );
    assert(  x.has( key{ true } ) );

    x.make( t, true );
    auto &tf = x.make( t, false );

    std::cout << "Lots of asserts comming...\n";

    assert( !x.has( key{ true } ) );
    assert( !x.has( key{ false } ) );
    assert( !x.has( key{ false, true } ) );
    assert( !x.has( key{ false, false } ) );
    assert(  x.has( key{ true, true } ) );
    assert(  x.has( key{ true, false } ) );
    assert( !x.has( key{ true, false, true } ) );

    x.make( tf, true );
    assert(  x.has( key{ true, false, true } ) );

    return 0;
}
