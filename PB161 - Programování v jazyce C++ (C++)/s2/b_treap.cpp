#include <cassert>
#include <vector>
#include <memory>
#include <iostream>

/* Datová struktura «treap» kombinuje binární vyhledávací strom a
 * binární haldu – hodnotu, vůči které tvoří vyhledávací strom
 * budeme nazývat «klíč» a hodnotu, vůči které tvoří haldu budeme
 * nazývat «priorita». Platí pak:
 *
 *  • «klíč» v každém uzlu je větší než klíč v jeho levém potomkovi,
 *    a zároveň je menší, než klíč v pravém potomkovi,
 *  • «priorita» je v každém uzlu větší nebo stejná, jako priority
 *    obou potomků.
 *
 * Smyslem haldové části struktury je udržet strom přibližně
 * vyvážený. Algoritmus vložení prvku pracuje takto:
 *
 *  1. na základě klíče vložíme uzel na vhodné místo tak, aby nebyla
 *     porušena vlastnost vyhledávacího stromu,
 *  2. je-li porušena vlastnost haldy, budeme «rotacemi» přesouvat
 *     nový uzel směrem ke kořenu, a to až do chvíle, než se tím
 *     vlastnost haldy obnoví.
 *
 * Budou-li priority přiděleny náhodně, vložení uzlu do větší
 * hloubky vede i k vyšší pravděpodobnosti, že tím bude vlastnost
 * haldy porušena; navíc rotace, které obnovují vlastnost haldy,
 * zároveň snižují maximální hloubku stromu. */

/* Implementujte typ ‹treap›, který bude reprezentovat množinu
 * pomocí datové struktury «treap» a poskytovat tyto operace (‹t› je
 * hodnota typu ‹treap›, ‹k›, ‹p› jsou hodnoty typu ‹int›):
 *
 *  • implicitně sestrojená instance ‹treap› reprezentuje prázdnou
 *    množinu,
 *  • ‹t.insert( k, p )› vloží klíč ‹k› s prioritou ‹p› (není-li
 *    uvedena, použije se náhodná); metoda vrací ‹true› pokud byl
 *    prvek skutečně vložen (dosud nebyl přítomen),
 *  • ‹t.erase( k )› odstraní klíč ‹k› a vrátí ‹true› byl-li
 *    přítomen,
 *  • ‹t.contains( k )› vrátí ‹true› je-li klíč ‹k› přítomen,
 *  • ‹t.priority( k )› vrátí prioritu klíče ‹k› (není-li přítomen,
 *    chování není definováno),
 *  • ‹t.clear()› smaže všechny přítomné klíče,
 *  • ‹t.size()› vrátí počet uložených klíčů,
 *  • ‹t.copy( v )›, kde ‹v› je reference na ‹std::vector< int >›,
 *    v lineárním čase vloží na konec ‹v› všechny klíče z ‹t› ve
 *    vzestupném pořadí,
 *  • metodu ‹t.root()›, které výsledkem je ukazatel ‹p›, pro který:
 *    ◦ ‹p->left()› vrátí obdobný ukazatel na levý podstrom,
 *    ◦ ‹p->right()› vrátí ukazatel na pravý podstrom,
 *    ◦ ‹p->key()› vrátí klíč uložený v uzlu reprezentovaném ‹p›,
 *    ◦ ‹p->priority()› vrátí prioritu uzlu ‹p›,
 *    ◦ je-li příslušný strom (podstrom) prázdný, ‹p› je ‹nullptr›.
 *  • konečně hodnoty typu ‹treap› nechť je možné přesouvat,
 *    kopírovat a také přiřazovat (a to i přesunem).
 *
 * Metody ‹insert›, ‹erase› a ‹contains› musí mít složitost lineární
 * k «výšce» stromu (při vhodné volbě priorit tedy očekávaně
 * logaritmickou k počtu klíčů). Metoda ‹erase› nemusí nutně
 * zachovat vazbu mezi klíči a prioritami (tzn. může přesunout klíč
 * do jiného uzlu aniž by zároveň přesunula prioritu). */



 void print_int_vector(std::vector<int> vec){
    std::cout << "Vector of size " << vec.size() << ":";
    for (int vert : vec) {
        std::cout << " " << vert; 
    }
    std::cout << "\n";
}

struct node{
    private:
        int k;
        int p;
        std::unique_ptr<node> l = nullptr;
        std::unique_ptr<node> r = nullptr;

    public:
        node(int k, int p) : k(k), p(p) {};
        node(const node& other) : k(other.k), p(other.p) {
            if (other.l != nullptr) l = std::make_unique<node>(*other.l);
            // does this use this constructor or will it just make a new unique pointer to something that already exists
            // if so, haven't I used this elsewhere with the thought that it simply creates a unique_ptr to an already constructed object?
            if (other.r != nullptr) r = std::make_unique<node>(*other.r);
        }
        ~node(){
            l = nullptr;
            r = nullptr;
        }

        int key() const {return k;}
        int priority() const {return p;}
        node* left() const {return l.get();}
        node* right() const {return r.get();}
        std::unique_ptr<node>* to_set_left() {return &l;}
        std::unique_ptr<node>* to_set_right() {return &r;}
        bool operator<(const node& other){
            return other.priority() != p ? other.priority() < p : other.key() < k;
        }

        void replace_or_del(std::vector<std::unique_ptr<node>*> path){
            if  (r == nullptr && l == nullptr)  {*path.back() = nullptr;        return;}
            if  (r == nullptr)                  {*path.back() = std::move(l);   return;}
            if  (l == nullptr)                  {*path.back() = std::move(r);   return;}

            std::unique_ptr<node>* next = &r;
            if ((*next)->l == nullptr){
                
                k = (*next)->k;
                std::unique_ptr<node> aux = std::move((*next)->r);
                r = std::move(aux);
            }
            else{
                while ((*next)->l != nullptr) {
                    next = (*next)->to_set_left();
                }
                k = (*next)->k;
                r->l = std::move((*next)->r);
            }
            
            // grab the leftmost member of the right subtree
            // replace the key in the deleted with the found nodes key 
            // move the right pointer of next to the left pointer of the og right subtree
        }

        void copy(std::vector<int> &v){
            if (l != nullptr) l->copy(v);
             //  std::cout << k << " ";
            v.push_back(k);
            if (r != nullptr) r->copy(v);
        }
};


struct treap{
    private:
        std::unique_ptr<node> t_root;
        int t_size = 0;
        void rotate(std::vector<std::unique_ptr<node>*> path){ // bottom->up is good, basically as complex top-down
             //  std::cout << "Starting to rotate, path is " << path.size() << std::endl;
            // if (path.size() > 1) std::cout << "Priorities: " << path[path.size() - 2]->get()->priority() << ": " << path.back()->get()->priority() << std::endl;
            while (path.size() > 1 && path[path.size() - 2]->get()->priority() < path.back()->get()->priority()){
                //  std::cout << "Issue found\n";
                if (*path.back() == *(path[path.size() - 2]->get()->to_set_left())) {
                    rotate_universal(path, &node::to_set_left, &node::to_set_right);
                }
                else {
                    rotate_universal(path, &node::to_set_right, &node::to_set_left);
                }
                path.pop_back();
           }
        }

        template <typename func>
        void rotate_universal(const std::vector<std::unique_ptr<node>*>& path, func cur_change, func next_change){
            std::unique_ptr<node> next = std::move(*path.back());
            std::unique_ptr<node> cur = std::move(*path[path.size() - 2]);

            *(((*cur).*cur_change)()) = std::move(*(((*next).*next_change)()));
            *(((*next).*next_change)()) = std::move(cur);

            *path[path.size() - 2] = std::move(next);
        }
        void rotate_right(std::vector<std::unique_ptr<node>*> path){
            std::unique_ptr<node> next = std::move(*path.back());
            std::unique_ptr<node> cur = std::move(*path[path.size() - 2]);

            *cur->to_set_left() = std::move(*next->to_set_right());
            *next->to_set_right() = std::move(cur);

            *path[path.size() - 2] = std::move(next);
        }

        void rotate_left(std::vector<std::unique_ptr<node>*> path){
            std::unique_ptr<node> next = std::move(*path.back());
            std::unique_ptr<node> cur = std::move(*path[path.size() - 2]);

            *cur->to_set_right() = std::move(*next->to_set_left());
            *next->to_set_left() = std::move(cur);

            *path[path.size() - 2] = std::move(next);

        }

    public:
        treap() = default;
        treap(const treap& other) : t_size(other.t_size) {
            if (other.t_root != nullptr) t_root = std::make_unique<node>(*other.t_root);
        }
        treap(treap&& other) noexcept : t_root(std::move(other.t_root)), t_size(other.t_size){
            other.t_size = 0;
        }
        treap& operator=(const treap& other) {
            t_root = nullptr;
            t_size = other.t_size;
            if (other.t_root != nullptr) t_root = std::make_unique<node>(*other.t_root);
            return *this;
        }
        treap& operator=(treap&& other) noexcept {
            t_size = other.t_size;
            t_root = std::move(other.t_root);
            other.t_size = 0;
            return *this;
        }
        ~treap() {
            t_root = nullptr;
        }

        std::tuple<bool, std::vector<std::unique_ptr<node>*>> find(int k) {
            std::vector<std::unique_ptr<node>*> path;
            path.push_back(&t_root);
            node* cur = t_root.get();
            while (cur != nullptr){
                if (cur->key() == k) return {true, path};
                if (cur->key() > k){
                    path.push_back(cur->to_set_left());
                    cur = cur->left();
                }
                else {
                    path.push_back(cur->to_set_right());
                    cur = cur->right();
                }
            }
            return {false, path};
        }

        bool insert(int k, int p){
            auto[found, path] = find(k);
            //  std::cout << found << std::endl;
            if (found) return false;
            t_size++;
            *path.back() = std::make_unique<node>(k, p);
            // std::cout << "Node created\n";
            rotate(path);
            return true;
        }

        bool insert(int k) {
            return insert(k, rand());
        }

        bool erase(int k){
            auto[found, path] = find(k);
            if (!found) return false;
            (*path.back())->replace_or_del(path);
            t_size--;
            return true;
        }

        bool contains(int k){
            auto[found, _] = find(k);
            return found;
        }

        int priority(int k) {
            auto[found, path] = find(k);
            return path.back()->get()->priority();
        }

        void clear() {
            t_root = nullptr;
        }

        int size() const {
            return t_size;
        }

        void copy(std::vector<int> &v) const{
            if (t_root == nullptr) return;
            t_root->copy(v);
        }

        node* root() const {
            return t_root.get();
        }
};

int main()
{
    treap t;
    std::vector< int > vec;
    std::cout << "Treap and vec initialized\n";

    assert( t.size() == 0 );
    std::cout << "Size checked\n";
    assert( t.insert( 1, 0 ) );
    std::cout << "key 1 inserted\n";
    assert( !t.insert( 1, 1 ) );
    std::cout << "key 1 not inserted\n";

    t.copy( vec );
    assert(( vec == std::vector{ 1 } ));
    assert( t.root() != nullptr );
    assert( t.root()->left() == nullptr );
    assert( t.root()->right() == nullptr );
    assert( t.root()->key() == 1 );
    assert( t.root()->priority() == 0 );

    assert( t.contains( 1 ) );
    assert( !t.contains( 2 ) );
    assert( t.erase( 1 ) );
    assert( !t.erase( 1 ) );
    assert( !t.contains( 1 ) );
    assert( t.insert( 1, 0 ) );

    treap u = t;
    assert( t.contains( 1 ) );
    assert( u.contains( 1 ) );
    
    assert(u.insert(2, 0));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 2 } ));

    assert(u.erase(2));
    assert(u.insert(2, 1));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 2 } ));

    assert(u.insert(3, 2));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 2, 3 } ));
    assert(( u.root()->key() == 3 ));
    assert(( u.root()->left()->key() == 2 ));
    assert(( u.root()->left()->left()->key() == 1 ));

    assert(u.erase(2));

    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 3 } ));
    assert(( u.root()->key() == 3 ));
    assert(( u.root()->left()->key() == 1 ));

    assert(u.insert(5, 2));
    assert(u.insert(7, 1));
    assert(u.insert(6, 1));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 3, 5, 6, 7 } ));

    assert(u.insert(4, 4));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 3, 4, 5, 6, 7 } ));
    assert(( u.root()->key() == 4 ));

    assert(u.erase(4));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 3, 5, 6, 7 } ));
    assert(( u.root()->key() == 5 ));


    assert(u.insert(8, 1));
    assert(u.erase(7));
    assert(u.insert(7, 1));
    assert(u.erase(5));
    assert(u.erase(8));
    assert(u.erase(3));
    vec.clear();
    u.copy(vec);
    assert(( vec == std::vector{ 1, 6, 7 } ));
    assert(u.erase(6));
    assert(u.erase(7));
    assert(u.erase(1));
    assert(u.size() == 0);

    std::cout << "Done";
    return 0;
}
