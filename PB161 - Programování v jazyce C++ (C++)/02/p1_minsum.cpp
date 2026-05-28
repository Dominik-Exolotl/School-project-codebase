#include <cassert>
#include <vector>

/* Na vstupu dostanete posloupnost celočíselných hodnot (jako
 * instanci kontejneru ‹std::vector›). Vaším úkolem je rozdělit je
 * na kratší posloupnosti tak, že každá posloupnost je nejkratší
 * možná, ale zároveň je její součet alespoň ‹sum›. Výjimku tvoří
 * poslední posloupnost, pro kterou nemusí nutně existovat potřebné
 * prvky.
 *
 * Pořadí prvků musí být zachováno, tzn. zřetězením všech
 * posloupností na výstupu musí vzniknout původní posloupnost
 * ‹numbers›. */

auto minsum( const std::vector< int > &numbers, int sum ) {
    auto result = std::vector<std::vector<int>>();
    int cur_sum = 0;
    bool subset_not_started = true;
    for (int number: numbers) {
        
        if (subset_not_started) {
            result.emplace_back();
            subset_not_started ^= 1;
        }

        cur_sum += number;
        result.back().push_back(number);

        if (cur_sum >= sum) {
            cur_sum = 0;
            subset_not_started ^= 1;
        }
    }
    return result;
}

int main()
{
    assert(( minsum( std::vector{ 1, 2 }, 1 ) ==
               std::vector{ std::vector{ 1 }, { 2 } } ));
    assert(( minsum( std::vector{ 1, 2, 3, 4 }, 3 ) ==
             std::vector{ std::vector{ 1, 2 }, { 3 }, { 4 } } ));
    return 0;
}
