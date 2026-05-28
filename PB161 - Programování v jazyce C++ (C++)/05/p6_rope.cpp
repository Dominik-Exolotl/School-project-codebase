#include <cassert>
#include <memory>
#include <vector>
#include <iostream>

/* Lano je datová struktura, která reprezentuje sekvenci,
 * implementovaná jako binární strom, který má v listech klasická
 * pole a ve vnitřních uzlech udržuje celočíselné váhy. Sdílení
 * podstromů je dovolené a očekávané.
 *
 * Váhou uzlu se myslí celková délka sekvence reprezentovaná jeho
 * levým podstromem. Díky tomu lze lana spojovat a indexovat v čase
 * lineárním k «hloubce» stromu.¹
 *
 * Naprogramujte:
 *
 *  • konstruktor, který vytvoří jednouzlové lano z vektoru,
 *  • konstruktor, který spojí dvě stávající lana,
 *  • metodu ‹get( i )›, která získá ‹i›-tý prvek,
 *  • a ‹set( i, value )›, která ‹i›-tý prvek nastaví na ‹value›.
 *
 * Pro účely tohoto příkladu není potřeba implementovat žádnou formu
 * vyvažování.
 *
 * ¹ Spojení dvou lan lze za cenu dodatečné informace v uzlech, nebo
 *   pomalejší indexace, provést i v konstantním čase. */

struct rope{
    std::vector<double> vals = std::vector<double>();
    std::shared_ptr<rope> left = nullptr;
    std::shared_ptr<rope> right = nullptr;
    size_t weight = 0;

    bool has_aux_ptr = false;
    std::shared_ptr<rope> this_aux;

    rope(std::vector<double> values) : vals(values) {}
    rope(rope left_rope, rope right_rope) : weight(left_rope.size()) {
        // mělo brát REFERENCE - běžně probíhá implicitní konverze objektu na referenci na něj
        if (left_rope.has_aux_ptr) left = left_rope.this_aux;
        else{
            left = std::make_shared<rope>(left_rope);
            left_rope.this_aux = left;
        }
        if (right_rope.has_aux_ptr) right = right_rope.this_aux;
        else{
            right = std::make_shared<rope>(right_rope);
            right_rope.this_aux = right;
        }
    }

    double get(size_t i) const{
        if (vals.size() > 0) return vals.at(i);
        if (i < weight) return left->get(i);
        return right->get(i - weight);
    }

    void set(size_t i, double value){
        if (vals.size() > 0 && i > vals.size()) {
            vals.resize(i);
            vals[i] = value;
        }
        else if (vals.size() > 0) vals[i] = value;
        else if (i < weight) left->set(i, value);
        else right->set(i - weight, value);
    }

    size_t size() const{
        if (vals.size()) return vals.size();
        return weight + right->size();
    }
};

int main()
{
    rope h( { 104, 101, 108, 108, 111 } ),
         w( { 119, 111, 114, 108, 100 } );

    assert( h.get( 0 ) == 104 );
    assert( h.get( 4 ) == 111 );
    assert( w.get( 0 ) == 119 );
    assert( w.get( 4 ) == 100 );

    rope hw( h, w );
    assert( hw.get( 0 ) == 104 );
    assert( hw.get( 4 ) == 111 );
    assert( hw.get( 5 ) == 119 );
    assert( hw.get( 9 ) == 100 );

    rope hww( hw, w );
    assert( hww.get(  0 ) == 104 );
    assert( hww.get(  4 ) == 111 );
    assert( hww.get(  5 ) == 119 );
    assert( hww.get(  9 ) == 100 );
    assert( hww.get( 10 ) == 119 );
    assert( hww.get( 14 ) == 100 );

    const rope hhw( h, hw );
    assert( hhw.get( 0 ) == 104 );
    assert( hhw.get( 4 ) == 111 );
    assert( hhw.get( 5 ) == 104 );
    assert( hhw.get( 9 ) == 111 );
    assert( hhw.get( 10 ) == 119 );
    assert( hhw.get( 14 ) == 100 );

    h.set( 0, 120 );
    assert( h.get( 0 ) == 120 );
    assert( h.get( 4 ) == 111 );
    assert( w.get( 0 ) == 119 );
    assert( w.get( 4 ) == 100 );

    /* subtrees are shared */
    assert( hhw.get( 0 ) == 'x' );

    std::cout << "Done";

    return 0;
}
