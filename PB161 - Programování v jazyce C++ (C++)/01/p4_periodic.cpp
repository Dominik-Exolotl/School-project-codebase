#include <cstdint>
#include <cassert>

/* Najděte nejmenší nezáporné číslo ⟦n⟧ takové, že 64-bitový zápis
 * čísla ‹word› lze získat zřetězením nějakého počtu binárně
 * zapsaných kopií ⟦n⟧. Protože potřebný zápis ⟦n⟧ může obsahovat
 * levostranné nuly, do výstupního parametru ‹length› uložte jeho
 * délku v bitech. Je-li možné ‹word› sestavit z různě dlouhých
 * zápisů nějakého ⟦n⟧, vyberte ten nejkratší možný.
 *
 * Příklad: pro ‹word = 0x100000001› bude hledané ⟦n = 1⟧, protože
 * ‹word› lze zapsat jako dvě kopie čísla 1 zapsaného do 32 bitů. */

uint64_t QWORD_ONE = 1;

std::uint64_t periodic( std::uint64_t word, int &length ) {
    for (int i = 1; i <= 64; i <<= 1) {
        uint64_t subword = word & ((QWORD_ONE << i) - 1);

        uint64_t periodized = 0;
        for (int j = 0; j <= 64 / i; j++) {
            periodized <<= i;
            periodized += subword;
        }
        if (periodized == word){
            length = i;
            return subword;
        }
    }
    length = 64;
    return word;

}

/*
Misunderstood the 64bit requirement as a max size at first, thought the solution for that was pretty cool, though:

std::uint64_t periodic( std::uint64_t word, int &length ) {
    int word_size;
    uint64_t check_word;
    for (word_size = 1; word_size <= 64; word_size++){
        check_word = (my_size_one << word_size) - 1;
        std::cout << "checking " << word_size << " word is: " << word << " check is: " << check_word << "\n";
        if (check_word >= word) {
            std::cout << word_size << "\n";
            break;
        }
    }
    int left_zeroes = 0;
    for (int i = 1; i <= word_size; i++) {
        uint64_t subword = word & ((my_size_one << i) - 1);
        
        if (!(subword & (my_size_one << (i - 1)))){
            left_zeroes++;
        }
        else {
            left_zeroes = 0;
        }

        if (i - (word_size % i) != left_zeroes){
            std::cout << "Subword " << subword << " of size " << i << " skipped\n";
            continue;
        }

        uint64_t periodized = 0;
        for (int j = 0; j <= word_size / i; j++) {
            periodized <<= i;
            periodized += subword;
        }
        std::cout << "Subword: " << subword << " Left zeroes: " << left_zeroes << " Periodized: " << periodized << " Word size: " << word_size << " Subword size: " << i << " Periodized size: " << word_size + (i - (word_size % i)) << "\n";
        if (periodized == word){
            length = i;
            return subword;
        }
    }
    length = word_size;
    return word;
}
*/

int main()
{
    int length;

    assert( periodic( 0x100000001u, length ) == 1 );
    assert( length == 32 );
    assert( periodic( 0x1212121212121212u, length ) == 0x12 );
    assert( length == 8 );
    assert( periodic( 0x1234123412341234u, length ) == 0x1234 );
    assert( length == 16 );
    assert( periodic( 0, length ) == 0 );
    assert( length == 1 );
    assert( periodic( 1, length ) == 1 );
    assert( length == 64 );

    return 0;
}
