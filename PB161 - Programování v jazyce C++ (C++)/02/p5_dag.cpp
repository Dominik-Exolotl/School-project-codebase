#include <map>
#include <set>
#include <queue>
#include <cassert>

/* † Budeme opět pracovat s orientovaným grafem – tentokrát budeme
 * hledat cykly. Existuje na výběr několik algoritmů, ty založené na
 * prohledávání do hloubky jsou nejjednodušší. Graf je zadaný jako
 * hodnota typu ‹std::multimap› – více se o této reprezentaci
 * dozvíte v ukázce ‹d5_bfs›.
 *
 * Čistá funkce ‹is_dag› nechť vrátí ‹false› právě když ‹g› obsahuje
 * cyklus. Pozor, graf nemusí být souvislý. */

using graph = std::multimap< int, int >;

bool dfs_dag( const graph &g, int initial, std::set<int> &visited) {

    auto new_visited = std::set<int>();

    auto queue = std::queue<int>();

    queue.push(initial);

    while ( !queue.empty() )
    {
        auto vertex = queue.front();
        queue.pop();

        if (new_visited.contains(vertex)) return false;
        if (visited.contains(vertex)) continue;
        
        new_visited.insert(vertex);

        auto [ begin, end ] = g.equal_range( vertex );
        for ( ; begin != end; ++ begin ){
            auto[_, next] = *begin;
            queue.push(next);
        }
    }
    visited.merge(new_visited);
    return true;
}

bool dfs_dag_rec( const graph &g, int cur, std::set<int> &visited, std::set<int> &path) {
    
    if (path.contains(cur)) return false;
    if (visited.contains(cur)) return true;
    
    path.insert(cur);

    auto [ begin, end ] = g.equal_range( cur );
    for ( ; begin != end; ++ begin ){
        auto[_, next] = *begin;
        bool retval = dfs_dag_rec(g, next, visited, path);
        if (!retval) return false;
    }
    path.erase(cur);

    return true;
}


bool is_dag( const graph &g ) {
    auto visited = std::set<int>();
    auto path = std::set<int>();
    for (auto[_, key] : g){
        if (visited.contains(key)) continue;

        bool retval = dfs_dag_rec(g, key, visited, path);
        if (!retval) return false;
    }
    return true;
}

int main()
{
    assert(  is_dag( graph{ { 1, 2 } } ) );
    assert( !is_dag( graph{ { 1, 1 } } ) );
    assert(  is_dag( graph{ { 1, 2 }, { 1, 3 }, { 2, 3 } } ) );

    graph g{ { 1, 2 }, { 1, 3 }, { 2, 4 }, { 2, 5 }, { 3, 4 } };
    assert( is_dag( g ) );

    graph h{ { 1, 2 }, { 1, 3 }, { 2, 4 }, { 2, 5 }, { 5, 1 } };
    assert( !is_dag( h ) );

    graph k{ { { 0, 3 }, { 1, 2 }, { 3, 1 }, { 3, 2 }, { 4, 1 }, { 4, 2 }, { 5, 1 } } };
    assert(is_dag(k));


    return 0;
}
