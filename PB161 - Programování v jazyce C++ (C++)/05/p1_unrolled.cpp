#include <cassert>
#include <array>
#include <memory>
#include <iostream>

/* Předmětem tohoto cvičení je datová struktura, tzv. „rozbalený“
 * zřetězený seznam. Typ, který bude strukturu zastřešovat, by měl
 * mít metody ‹begin›, ‹end›, ‹empty› a ‹push_back›. Ukládat budeme
 * celá čísla.
 *
 * Rozdíl mezi běžným zřetězeným seznamem a rozbaleným seznamem
 * spočívá v tom, že ten rozbalený udržuje v každém uzlu několik
 * hodnot (pro účely tohoto příkladu 4). Samozřejmě, poslední uzel
 * nemusí být zcela zaplněný. Aby měla taková struktura smysl,
 * požadujeme, aby byly hodnoty uloženy přímo v samotném uzlu, bez
 * potřeby další alokace paměti.
 *
 * Návratová hodnota metod ‹begin› a ‹end› bude „pseudo-iterátor“:
 * bude poskytovat prefixový operátor zvětšení o jedničku
 * (pre-increment), rovnost a operátor dereference. Více informací
 * o tomto typu objektu naleznete například v ukázce ‹d1_queue›.
 *
 * V tomto příkladu není potřeba implementovat mazání prvků. */

struct unrolled;
struct unrolled_iterator;


struct unrolled_node{
    std::array<double, 4> vals = std::array<double, 4>();
    std::unique_ptr<unrolled_node> next = nullptr;
    unrolled* origin;

    unrolled_node(double init_val, unrolled* origin) : origin(origin) {
        vals[0] = init_val;
    }
    ~unrolled_node(){
        next = nullptr;
    }
    // tady měl být index
};
struct unrolled_iterator{
    size_t counter = 0;
    unrolled_node* cur = nullptr;
    unrolled* origin;
    // origin jsou zbytečné
    unrolled_iterator(size_t ctr, unrolled_node* cur, unrolled* og) : counter(ctr), cur(cur), origin(og) {};

    unrolled_iterator& operator++(){
        counter++;
        if (cur != nullptr && counter % 4 == 0) cur = cur->next.get();
        return *this;
    }

    auto operator*() const{
        return cur->vals[counter % 4];
    }

    auto operator==(unrolled_iterator* other) const{
        return origin == other->origin && counter == other->counter;
    }

    auto operator==(unrolled_iterator other) const{
        return origin == other.origin && counter == other.counter;
    }

    auto operator!=(unrolled_iterator other) const{
        return !(*this == other);
    }
};

struct unrolled {
    std::unique_ptr<unrolled_node> head = nullptr;
    unrolled_node* tail_tip = nullptr;
    size_t size = 0;

    auto empty() const { return size == 0; }
    auto begin() { return unrolled_iterator(0, head.get(), this); }
    auto end() { return unrolled_iterator(size, nullptr, this); }
    // měl vracet poslední node se size+1, nebo se toto mělo pořešit v definici iterátoru
    // (pomocí přidání size a kontroly, jestli counter nepřetekl size)
    unrolled* push_back(double value) {
        if (!head) {
            head = std::make_unique<unrolled_node>(value, this);
            head->vals[0] = value;
            tail_tip = head.get();
        } else if (size % 4 == 0) {
            tail_tip->next = std::make_unique<unrolled_node>(value, this);
            tail_tip = tail_tip->next.get();
            tail_tip->origin = this;
        } else {
            tail_tip->vals[size % 4] = value;
        }
        size++;
        return this;
    }
    ~unrolled() {
        head.reset();
        tail_tip = nullptr;
    }
};;

int main()
{
    /* Basic properties of an empty list. */
    unrolled u;
    assert( u.empty() );
    assert( !( u.begin() != u.end() ) );

    /* Basic properties of a non-empty list. */

    u.push_back( 3 );
    assert( !u.empty() );
    auto i = u.begin();

    assert( i != u.end() );
    ++ i;
    assert( !( i != u.end() ) );

    /* Helper function to check the content of the list. */
    
    // std::cout << (u.begin().cur->vals[1]) << "\n";

    auto check = [&]( int total )
    {
        int count = 0;
        for ( int x : u ){
            assert( x == count++ + 3 );}
        assert( count == total );
    };

    /* Add things to the list and check they are there. */

    check( 1 );

    for ( int i = 0; i < 10; ++i )
    {
        u.push_back( 4 + i );
        check( 2 + i );
    }

    std::cout << "Done\n";

    return 0;
}
