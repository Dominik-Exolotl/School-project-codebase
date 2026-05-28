#include <cassert>
#include <cstdlib>

/* Nezáporná čísla ‹a›, ‹b› zapíšeme v poziční soustavě o základu
 * ‹base›. Spočtěte hammingovu vzdálenost těchto dvou zápisů (přitom
 * zápis kratšího čísla podle potřeby doplníme levostrannými
 * nulami). */

int hamming( int a, int b, int base ) {
    int distance = 0, right_dist = 0;
    while (a > 0 || b > 0){
        right_dist = abs(a % base - b % base);
        distance += right_dist > base / 2 ? base - right_dist : right_dist;
        a /= base;
        b /= base;
    }
    return distance;
}

int main()
{
    assert( hamming( 1, 3, 2 ) == 1 );
    assert( hamming( 1, 3, 3 ) == 2 );
    assert( hamming( 3, 3, 3 ) == 0 );
    assert( hamming( 0, 1, 3 ) == 1 );
    assert( hamming( 0, 2, 3 ) == 1 );
    assert( hamming( 0, 14, 16 ) == 2 );
    assert( hamming( 14, 0, 16 ) == 2 );
    assert( hamming( 14, 12, 16 ) == 2 );
    assert( hamming( 12, 14, 16 ) == 2 );

    return 0;
}
