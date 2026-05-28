#include <cassert>
#include <set>
#include <memory>
#include <typeinfo>
#include <iostream>
#include <string>

/* This exercise will be another take on a set of numbers. This
 * time, we will add a capability to filter the numbers on output.
 * It will be possible to change the filter applied to a given set
 * at runtime. */

/* The «base class» for representing filters will contain a single
 * pure ‹virtual› method, ‹accept›. The method should be marked
 * ‹const›. */

class filter {
    public:
        virtual bool accept(int ) const = 0;
        virtual ~filter() = default;
};

/* The ‹set› (which we will implement below) will «own» the filter
 * instance and hence will use a ‹unique_ptr› to hold it. */

using filter_ptr = std::unique_ptr< filter >;
using og_iter = std::set<int>::iterator;

/* The ‹set› should have standard methods: ‹add› and ‹has›, the
 * latter of which will respect the configured filter (i.e. items
 * rejected by the filter will always test negative on ‹has›). The
 * method ‹set_filter› should set the filter. If no filter is set,
 * all numbers should be accepted. Calling ‹set_filter› with a
 * ‹nullptr› argument should clear the filter. */

/* Additionally, ‹set› should have ‹begin› and ‹end› methods (both
 * ‹const›) which return very simple iterators that only provide
 * «dereference» to an ‹int› (value), pre-increment and inequality.
 * It is a good idea to keep «two» instances of
 * ‹std::set< int >::iterator› in attributes (in addition to a
 * pointer to the output filter): you will need to know, in the
 * pre-increment operator, that you ran out of items when skipping
 * numbers which the filter rejected. */

class set_iterator{
    private:
        og_iter set_iter;
        og_iter end;
        filter* sieve;
        void skip_vals(){
            while (set_iter != end && sieve && !(sieve->accept(*set_iter))) {
                ++set_iter;
            }
        }
    public:
        set_iterator(og_iter cur, og_iter end, filter* sieve) : set_iter(cur), end(end), sieve(sieve) {}
        int operator*() {
            skip_vals();
            return *set_iter;
        }
        set_iterator &operator++(){
            ++set_iter;
            skip_vals();
            return *this;
        }
        bool operator!=(const set_iterator& other) const {
            return this->set_iter != other.set_iter &&
                   (other.sieve == this->sieve ||
                    typeid(other.sieve) == typeid(this->sieve));
        }
};
class set {
    private:
        std::set<int> data;
        filter_ptr sieve;
    public:
        void add(int num) {data.insert(num);}
        bool has(int num) {return data.contains(num) && (!sieve || sieve->accept(num));}
        void set_filter(filter_ptr new_filter) {sieve = std::move(new_filter);}
        set_iterator begin() {
            return {data.begin(), data.end(), sieve.get()};
        }
        set_iterator end() {
            return {data.end(), data.end(), sieve.get()};
        }
};

/* Finally, implement a filter that only accepts odd numbers. */

class odd : public filter{
    public:
        bool accept(int num) const override {/*std::cout << num << "\n"; */return num % 2;}
        //odd() {std::cout << "filter created\n";}
};

int main()
{
    set s;
    for ( int i : { 1, 2, 3, 4 } )
        s.add( i );

    assert( s.has( 1 ) );
    assert( s.has( 2 ) );

    int j = 0;
    for ( int i : s )
        assert( i == ++j );
    assert( j == 4 );

    s.set_filter( std::make_unique< odd >() );
    assert(  s.has( 1 ) );
    assert( !s.has( 2 ) );

    for ( int i : s )
        assert( i % 2 == 1 );

    j = 0;
    for ( int i : s )
        j ++, i ++;
    assert( j == 2 );

    s.add( 0 );
    assert( *s.begin() == 1 );

    return 0;
}
