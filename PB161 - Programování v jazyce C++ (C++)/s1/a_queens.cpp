#include <cstdint>
#include <cassert>
// #include <iostream>

/* V této úloze budete programovat řešení tzv. problému osmi
 * královen (osmi dam). Vaše řešení bude predikát, kterého vstupem
 * bude jediné 64-bitové bezznaménkové číslo (použijeme typ
 * ‹uint64_t›), které popisuje vstupní stav šachovnice: šachovnice
 * 8×8 má právě 64 polí, a pro reprezentaci každého pole nám stačí
 * jediný bit, který určí, je-li na tomto políčku umístěna královna.
 *
 * Políčka šachovnice jsou uspořádána počínaje levým horním rohem
 * (nejvyšší, tedy 64. bit) a postupují zleva doprava (druhé pole
 * prvního řádku je uloženo v 63. bitu, tj. druhém nejvyšším) po
 * řádcích zleva doprava (první pole druhého řádku je 56. bit),
 * atd., až po nejnižší (první) bit, který reprezentuje pravý dolní
 * roh.
 *
 * Predikát nechť je pravdivý právě tehdy, není-li žádná královna na
 * šachovnici ohrožena jinou. Program musí pracovat správně i pro
 * případy, kdy je na šachovnici jiný počet královen než 8.
 * Očekávaná složitost je v řádu 64² operací – totiž O(n²) kde ⟦n⟧
 * představuje počet políček.
 *
 * Poznámka: preferované řešení používá pro manipulaci se šachovnicí
 * pouze bitové operace a zejména nepoužívá standardní kontejnery.
 * Řešení, které bude nevhodně používat kontejnery (spadá sem např.
 * jakékoliv použití ‹std::vector›) nemůže získat známku A. */

const uint64_t row_ones = 0xff;
const uint64_t col_ones = 0x0101010101010101;
const uint64_t many_bit_one = 0x1;

bool queens( std::uint64_t board ) {

    // i = column number
    for (int i = 0; i < 8; i++) {

        // two in a column
        uint64_t col = board & (col_ones << i);
        if (col && (col & (col - 1))) {
            // std::cout << "Column issue\n";
            return false;
        }

        // skips the main diagonals
        if (i == 7){
            continue;
        }

        // right-down diagonal middle to top_right
        uint64_t right_down = 0;
        for (int j = i; j >= 0; j--) {
            right_down |= many_bit_one << (i - j + 8 * (7 - j));
        }
        // std::cout << right_down << "\n\n";
        uint64_t diagonal = board & right_down;
        if (diagonal && (diagonal & (diagonal - 1))) {
            // std::cout << "Right-down diagonal 8 - 14 issue\n";
            return false;
        }

        uint64_t left_down = 0;
        for (int j = i; j >= 0; j--){
            left_down |= many_bit_one << (63 - i - 7 * j);
        }
        // std::cout << left_down << "\n\n";
        diagonal = board & left_down;
        if (diagonal && (diagonal & (diagonal - 1))) {
            // std::cout << "Left-down diagonal 8 - 14 issue\n";
            return false;
        }

    }

    // i = row number
    for (int i = 0; i < 8; i++) {

        // two in a row
        uint8_t row = (board >> (i * 8)) & row_ones;
        if (row && (row & (row - 1))) {
            // std::cout << "Row issue\n";
            return false;
        }

        //right-down diagonal bottom-left to middle
        uint64_t right_down = 0;
        for (int j = i; j >= 0; j--) {
            right_down |= many_bit_one << (7 - (i - j) + 8 * j);
        }
        // std::cout << right_down << "\n\n";
        uint64_t diagonal = board & right_down;
        if (right_down && (diagonal & (diagonal - 1))) {
            // std::cout << "Right-down diagonal 0 - 7 issue\n";
            return false;
        }

        uint64_t left_down = 0;
        for (int j = i; j >= 0; j--){
            left_down |= many_bit_one << (8 * i - 7 * j);
        }
        // std::cout << left_down << "\n\n";
        diagonal = board & left_down;
        if (diagonal && (diagonal & (diagonal - 1))) {
            // std::cout << "Left-down diagonal 0 - 7 issue\n";
            return false;
        }
    }

    return true;
}

int main()
{
    // std::cout << "Can't f-ing orientate myself in this shit...\n\n";
    assert( queens( 0 ) );
    assert( !queens( 3 ) );
    assert( !queens( 4616189892932796416 ) );
    assert( !queens( 146402722286141696 ) );
    assert( !queens( 257 ) );
    assert( !queens( 258 ) );
    assert( !queens( 513 ) );
    assert( queens( 146402722285879556 ) );
    assert( !queens( 10739517442  ) );
    assert( !queens( 3 ) );

    return 0;
}
