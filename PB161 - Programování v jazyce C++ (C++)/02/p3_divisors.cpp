#include <vector>
#include <cassert>
#include <cmath>

/* Nalezněte všechny prvočíselné dělitele čísla ‹num› a vložte je do
 * vektoru ‹divs›. Počáteční hodnota parametru ‹divs›:
 *
 *  • obsahuje právě všechny prvočíselné dělitele všech čísel «ostře
 *    menších» než ‹num›,
 *  • je vzestupně seřazená.
 *
 * «Výstupní» podmínkou pro vektor ‹divs› je:
 *
 *  • obsahuje všechna čísla, která obsahoval na vstupu,
 *  • zároveň obsahuje všechny prvočíselné dělitele čísla ‹num›,
 *  • je vzestupně seřazený.
 *
 * Funkce musí pracovat «efektivně». Určit vhodnou časovou složitost
 * je v této úloze součástí zadání. */

/*
    It was enough to simply go through divisors in divs, since they're large enough
*/
void add_divisors( int num, std::vector< int > &divs ) {
    int first_new = divs.empty() ? 2 : divs.back() + 1; // the mistake was here - I flipped the possible values
    auto potential = std::vector<int>();
    bool num_is_prime = true;

    // all possible divisors larger than last div in divs
    for (int i = first_new; i <= num / 2; i++){
        potential.push_back(i);
    }

    // sieve of Eratosthenes with num-is-prime check
    for (int div : divs){
        for (std::size_t i = first_new % div == 0 ? 0 : div - first_new % div; i < potential.size(); i += div){
            potential[i] = 0;
        }
        num_is_prime &= !(num % div == 0);
    }

    // sieve of Eratosthenes, adding of primes to divs, num-is-prime check
    for (std::size_t i = 0; i < potential.size(); i++) {

        if (potential.at(i) == 0){
            continue;
        }

        if (num % potential.at(i) == 0) {
            divs.push_back(potential.at(i));
            num_is_prime = false;
        }

        for (std::size_t j = 2 * i; j < potential.size(); j += i){
            if (potential.at(j) == 0) continue;
            if (potential.at(j) % potential[i] == 0){
                potential[j] = 0;
            }
        }

    }

    if (num_is_prime) {
        divs.push_back(num);
    }
    
}

int main()
{
    std::vector< int > divs{ 2, 3, 5 };

    add_divisors( 7, divs );
    assert( divs.size() == 4 );
    assert( divs.back() == 7 );

    add_divisors( 8, divs );
    assert( divs.size() == 4 );

    add_divisors( 9, divs );
    assert( divs.size() == 4 );

    add_divisors( 10, divs );
    assert( divs.size() == 4 );
    assert( divs[ 0 ] == 2 );
    assert( divs[ 1 ] == 3 );
    assert( divs[ 2 ] == 5 );
    assert( divs[ 3 ] == 7 );

    add_divisors(143, divs);
    assert( divs.size() == 6 );
    assert( divs[ 0 ] == 2 );
    assert( divs[ 1 ] == 3 );
    assert( divs[ 2 ] == 5 );
    assert( divs[ 3 ] == 7 );
    assert( divs[ 4 ] == 11 );
    assert( divs[ 5 ] == 13 );

    add_divisors(0, divs);
    add_divisors(1, divs);
    add_divisors(2, divs);
    add_divisors(3, divs);
    add_divisors(4, divs);
    add_divisors(13, divs);

    return 0;
}
