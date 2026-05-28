#include <cassert>

/* Funkce ‹digit_sum› sečte cifry nezáporného čísla ‹num› v zápisu
 * o základu ‹base›. Je-li výsledek ve stejném zápisu víceciferný,
 * sečte cifry tohoto výsledku, atd., až je výsledkem jediná cifra,
 * kterou vrátí jako svůj výsledek. */

// int digit_sum( int num, int base ) {
//     int sum_sum = 0;
//     do {
//         sum_sum = 0;
//         while (num > 0) {
//             sum_sum += num % base;
//             num /= base;
//         }
//         if (num == 0) {
//             num = sum_sum;
//         }
//         std::cout << sum_sum << " <-- " << num << "\n";
//     } while (sum_sum != sum_sum % base);
    
//     return sum_sum;
// }

int digit_sum( int num, int base ) {
    int dig_sum = 0;
    while (num > 0) {
        dig_sum += num % base;
        num /= base;
    }
    return dig_sum == 0 || dig_sum == dig_sum % base ? dig_sum : digit_sum(dig_sum, base);
}

int main()
{
    assert( digit_sum( 0b1, 2 ) == 1 );
    assert( digit_sum( 0b11, 2 ) == 1 );
    assert( digit_sum( 0b111, 2 ) == 1 );
    assert( digit_sum( 731, 10 ) == 2 );
    assert( digit_sum( 777, 8 ) == 7 );

    return 0;
}
