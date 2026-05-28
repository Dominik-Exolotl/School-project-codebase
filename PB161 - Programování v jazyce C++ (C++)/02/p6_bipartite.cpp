#include <map>
#include <vector>
#include <set>
#include <queue>
#include <cassert>

/* Rozhodněte, zda je zadaný neorientovaný graf bipartitní (tzn.
 * jeho vrcholy lze rozdělit do dvou množin ⟦A, B⟧ tak, že každá
 * hrana má jeden vrchol v ⟦A⟧ a jeden v ⟦B⟧). Protože graf je
 * neorientovaný, seznamy sousedů na vstupu jsou symetrické. */

using edges = std::vector< int >;
using graph = std::map< int, edges >;


bool is_bipartite( const graph &g ) {
    auto parts = std::map<bool, std::set<int>>{{true, std::set<int>()}, {false, std::set<int>()}};

    auto queue = std::queue<std::pair<int, bool>>();

    for (auto[start, _] : g) {

        // if (parts[true].empty() && parts[false].empty()) parts[true].emplace(vertex);

        if (parts[true].contains(start) || parts[false].contains(start)) continue;

        queue.emplace(start, true);

        while (!queue.empty()){


            auto[cur, left_right] = queue.front();
            queue.pop();

            if (parts[!left_right].contains(cur) ) return false;
            if (parts[left_right].contains(cur)) continue;


            parts[left_right].insert(cur);
            
            for (int next : g.at(cur)){
                auto to_add = std::pair{next, !left_right};
                queue.push(to_add);
            }

        }
    }
    return true;
}

int main()
{
    assert(  is_bipartite( graph() ) );
    assert(  is_bipartite( graph{ { 1, {} } } ) );
    assert(  is_bipartite( graph{ { 1, { 2 } }, { 2, { 1 } } } ) );
    assert(  is_bipartite( graph{ { 1, {} }, { 2, {} } } ) );

    graph g{ { 1, { 2, 3 } }, { 2, { 1, 3 } }, { 3, { 1, 2 } } };
    assert( !is_bipartite( g ) );

    graph h{ { 1, { 2 } }, { 2, { 1, 3 } }, { 3, { 2 } } };
    assert( is_bipartite( h ) );

    graph i{ { 1, { 2, 3 } }, { 2, { 1 } }, { 3, { 1 } } };
    assert( is_bipartite( i ) );

    graph j{ { -1, { -2 } }, { -2, { -1 } },
             { 1, { 2, 3 } }, { 2, { 1, 3 } }, { 3, { 1, 2 } } };
    assert( !is_bipartite( j ) );

    // std::cout << "Done!\n";

    return 0;
}
