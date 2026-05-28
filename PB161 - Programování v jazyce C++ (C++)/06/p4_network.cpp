#include <cassert>
#include <vector>
#include <iostream>

/* V tomto cvičení budeme definovat síť počítadel, přičemž každý
 * uzel má jedno počítadlo znaménkového typu, které je iniciálně
 * nastavené na nulu, a události které počítadlo mění se šíří po
 * síti podle pravidel uvedených níže. Každý uzel může mít libovolný
 * počet příchozích i odchozích spojení. */

/* Události jsou tří typů: ‹reset›, který nastaví počítadlo na 0,
 * ‹increment› ho zvýší o jedna a ‹decrement› ho o jedna sníží. */

using event = int;
const event event_reset = 0;
const event event_increment = 1;
const event event_decrement = 2;

/* Abstraktní bázová třída ‹node› určí polymorfní rozhraní:
 *
 *  • ‹react› s jediným argumentem typu ‹event› (popisuje událost
 *    podle konstant výše),
 *  • ‹connect› která přijme odkaz (referenci) na jiný uzel (typ
 *    ‹node›) a vytvoří spojení, které směruje od aktuálního uzlu
 *    k tomu, který je zadaný v parametru,
 *  • ‹read›, «konstantní» metoda, která vrátí aktuální hodnotu
 *    počítadla.
 *
 * Dobře si rozmyslete, které metody muí být virtuální a které
 * nioliv. */

class node {
    protected:
        int ctr = 0;
        std::vector<node*> outgoing;
        void react_change_self(event to_do){
            switch(to_do){
                case event_reset:
                    ctr = 0;
                    break;
                case event_increment:
                    ctr++;
                    break;
                case event_decrement:
                    ctr--;
                    break;
            }
        }
    public:
        virtual void react(event) = 0;
        void connect(node& other) {outgoing.push_back(&other);}
        int read() const {return ctr;}

};

/* Následují již konkrétní typy uzlů. Každý uzel nejprve aplikuje
 * příchozí událost na svoje vlastní počítadlo, poté ho přepošle
 * všem svým sousedům. Implementujte tyto typy:
 *
 *  • ‹forward› přepošle stejnou událost, jakou obrdržel,
 *  • ‹invert› pošle opačnou událost (reset je opačný sám sobě),
 *  • ‹gate› přepošle stejnou událost, ale pouze je-li nová hodnota
 *    počítadla kladná. */

class forward : public node {
    public:
        void react(event to_do) override {
            this->react_change_self(to_do);

            for (node* other : outgoing){
                other->react(to_do);
            }
        }
};
class invert : public node {
    public:
        void react(event to_do) override {
            this->react_change_self(to_do);

            for (node* other : outgoing){
                other->react((to_do * 2) % 3);
            }
        }
};
class gate : public node {
    public:
        void react(event to_do) override {
            this->react_change_self(to_do);
            if (this->ctr <= 0) return;

            for (node* other : outgoing){
                other->react(to_do);
            }
        }
};

int main()
{
    const int reset = 0,
              increment = 1,
              decrement = 2;

    forward source, sink_0, sink_1;
    gate g_0, g_1;
    invert inv;

    const invert &c_inv = inv;

    assert( source.read() == 0 );
    assert( c_inv.read() == 0 );

    source.connect( g_0 );
    source.connect( inv );
    inv.connect( g_1 );

    g_0.connect( sink_0 );
    inv.connect( sink_0 );

    source.connect( sink_1 );
    g_0.connect( sink_1 );

    source.react( event( increment ) );

    assert( source.read() == 1 );
    assert( g_0.read()    == 1 );
    assert( inv.read()    == 1 );
    assert( g_1.read()    == -1 );
    assert( sink_0.read() == 0 );
    assert( sink_1.read() == 2 );

    source.react( event( increment ) );

    assert( source.read() == 2 );
    assert( g_0.read()    == 2 );
    assert( inv.read()    == 2 );
    assert( g_1.read()    == -2 );
    assert( sink_0.read() == 0 );
    assert( sink_1.read() == 4 );

    source.react( event( decrement ) );

    assert( source.read() == 1 );
    assert( g_0.read()    == 1 );
    assert( inv.read()    == 1 );
    assert( g_1.read()    == -1 );
    assert( sink_0.read() == 0 );
    assert( sink_1.read() == 2 );

    source.react( event( reset ) );

    assert( source.read() == 0 );
    assert( g_0.read()    == 0 );
    assert( inv.read()    == 0 );
    assert( g_1.read()    == 0 );
    assert( sink_0.read() == 0 );
    assert( sink_1.read() == 0 );

    source.react( event( decrement ) );

    assert( source.read() == -1 );
    assert( g_0.read()    == -1 );
    assert( inv.read()    == -1 );
    assert( g_1.read()    == 1 );
    assert( sink_0.read() == 1 );
    assert( sink_1.read() == -1 );

    return 0;
}
