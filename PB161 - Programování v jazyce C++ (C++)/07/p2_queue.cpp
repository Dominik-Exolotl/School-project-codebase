#include <cassert>
#include <memory>
#include <iostream>

/* Naprogramujte typ ‹queue›, který bude reprezentovat «omezenou»
 * frontu celých čísel (velikost fronty je zadaná jako parametr
 * konstruktoru), s metodami:
 *
 *   • ‹pop()› – vrátí nejstarší vložený prvek,
 *   • ‹push( x )› – vloží nový prvek ‹x› na konec fronty,
 *   • ‹empty()› vrátí ‹true› je-li fronta prázdná.
 *
 * Metody ‹pop› a ‹push› nechť v případě selhání skončí výjimkou
 * ‹queue_empty› resp. ‹queue_full›. Všechny operace musí mít
 * složitost O(1). Metody ‹push› ani ‹pop› nesmí alokovat dodatečnou
 * paměť. */

struct queue_empty : public std::exception {
    const char* what() const noexcept override {
        return "Trying to pop() from an empty queue!";
    }
};
struct queue_full : public std::exception {
    const char* what() const noexcept override {
        return "Trying to push() into a full queue!";
    }
};

struct queue {
    private:
        std::unique_ptr<int[]> buffer; // měl být vector, tohle je prý disgusting
        size_t head = 0; // head a count stačilo
        size_t tail = 0;
        size_t size = 0;
        size_t max_size;
    public:
        queue(int maximum) : buffer(std::make_unique<int[]>(maximum)), max_size(maximum) {}

        int pop() {
            if (size == 0) throw queue_empty();
            int retval = buffer[head];
            head = (head + 1) % max_size;
            size--;
            return retval;
        }

        void push(int x) {
            if (size == max_size) throw queue_full();
            buffer[tail] = x;
            tail = (tail + 1) % max_size;
            size++;
        }

        bool empty() const { return size == 0; }
};

int main()
{
    queue q( 4 );
    assert( q.empty() );

    {
        bool throws = false;
        try
        {
            q.pop();
        }
        catch ( queue_empty & )
        {
            throws = true;
        }

        assert( throws );
    }


    q.push( 42 );
    assert( !q.empty() );
    q.push( 1729 );
    q.push( 6174 );
    q.push( 2520 );

    assert( q.pop() == 42 );
    q.push( 3435 );

    {
        bool throws = false;
        try
        {
            q.push( 666 );
        } catch ( queue_full & )
        {
            throws = true;
        }

        assert( throws );
    }

    assert( q.pop() == 1729 );
    assert( q.pop() == 6174 );

    return 0;
}
