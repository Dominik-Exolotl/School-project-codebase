#include <cassert>
#include <stdexcept>
#include <vector>
#include <map>
#include <memory>
#include <iostream>

/* Uvažujme stromovou strukturu, která má 4 typy uzlů, a která
 * představuje zjednodušený JSON:
 *
 *  • ‹node_bool› – listy typu ‹bool›,
 *  • ‹node_int› – listy typu ‹int›,
 *  • ‹node_array› – indexované celými čísly souvisle od nuly,
 *  • ‹node_object› – klíčované libovolnými celými čísly.
 *
 * Typ ‹tree› pak reprezentuje libovolný takový strom (včetně
 * prázdného a jednoprvkového). Pro hodnoty ‹t› typu ‹tree›, ‹n›
 * libovolného výše uvedeného typu ‹node_X› a ‹idx› typu ‹int›, jsou
 * všechny níže uvedené výrazy dobře utvořené.
 *
 * Práce s hodnotami typu ‹tree›:
 *
 *  • ‹t.is_null()› – vrátí ‹true› reprezentuje-li tato hodnota
 *    «prázdný strom»,
 *  • ‹*t› – platí-li ‹!t.is_null()›, jsou ‹(*t)› a ‹n› záměnné,
 *    jinak není definováno,
 *  • implicitně sestrojená hodnota reprezentuje prázdný strom,
 *  • hodnoty typu ‹tree› lze také vytvořit volnými funkcemi
 *    ‹make_X›, kde výsledkem je vždy strom s jediným uzlem typu
 *    ‹node_X› (v případě ‹make_bool› resp. ‹make_int› s hodnotou
 *    ‹false› resp. ‹0›, není-li v parametru uvedeno jinak).
 *
 * Hodnoty typu ‹node_X› lze sestrojit implicitně, a reprezentují
 * ‹false›, ‹0› nebo prázdné pole (objekt).
 *
 * Skalární operace (výsledkem je zabudovaný skalární typ):
 *
 *  • ‹n.is_X()› – vrátí ‹true›, je-li typ daného uzlu ‹node_X›
 *    (např. ‹is_bool()› určí, je-li uzel typu ‹node_bool›),
 *  • ‹n.size()› vrátí počet potomků daného uzlu (pro listy 0),
 *  • ‹n.as_bool()› vrátí ‹true› je-li ‹n› uzel typu ‹node_bool› a
 *    má hodnotu ‹true›, nebo je to uzel typu ‹node_int› a má
 *    nenulovou hodnotu, nebo je to neprázdný uzel typu ‹node_array›
 *    nebo ‹node_object›,
 *  • ‹n.as_int()› vrátí 1 nebo 0 pro uzel typu ‹node_bool›, hodnotu
 *    uloženou v uzlu ‹node_int›, nebo skončí výjimkou
 *    ‹std::domain_error›.
 *
 * Operace přístupu k potomkům:
 *
 *  • ‹n.get( idx )› vrátí odkaz (referenci) na potomka:
 *    ◦ s indexem (klíčem) ‹idx› vhodného typu tak, aby
 *      s ní bylo možné pracovat jako s libovolnou hodnotou typu
 *      ‹node_X›, nebo
 *    ◦ skončí výjimkou ‹std::out_of_range› když takový potomek
 *      neexistuje,
 *  • ‹n.copy( idx )› vrátí potomka na indexu (s klíčem) ‹idx› jako
 *    «hodnotu» typu ‹tree›, nebo skončí výjimkou
 *    ‹std::out_of_range› neexistuje-li takový.
 *
 * Operace, které upravují existující strom:
 *
 *  • ‹n.set( idx, t )› nastaví potomka na indexu nebo u klíče ‹i› na
 *    hodnotu ‹t›, přitom samotné ‹t› není nijak dotčeno, přitom:
 *    ◦ je-li ‹n› typu ‹node_array›, je rozšířeno dle potřeby tak,
 *      aby byl ‹idx› platný index, přitom takto vytvořené indexy
 *      jsou «prázdné»),
 *    ◦ je-li ‹n› typu ‹node_bool› nebo ‹node_int›, skončí
 *      s výjimkou ‹std::domain_error›,
 *  • ‹n.take( idx, t )› totéž jako ‹set›, ale podstrom je z ‹t›
 *    přesunut, tzn. metoda ‹take› nebude žádné uzly kopírovat a po
 *    jejím skončení bude platit ‹t.is_null()›.
 *
 * Všechny metody a návratové hodnoty referenčních typů musí správně
 * pracovat s kvalifikací ‹const›. Vytvoříme-li kopii hodnoty typu
 * ‹tree›, tato bude obsahovat kopii celého stromu. Je-li umožněno
 * kopírování jednotlivých uzlů, nemá určeno konkrétní chování. */

class tree;
class node;
class node_bool;
class node_int;
class node_array;
class node_object;


class tree {
    private:
        std::unique_ptr<node> root = nullptr;
    
    public:
        tree() = default;
        tree(const node& init) : root(std::make_unique<node>(init)) {}
        tree(const tree& other);
        tree(tree&& other) noexcept : root(std::move(other.root)) {std::cout << "Move constructor\n";}
        tree(std::unique_ptr<node> ptr) noexcept : root(std::move(ptr)) {}
        ~tree() {root = nullptr;}
        tree& operator=(tree&& other) noexcept {
            std::cout << "Move assignement\n";
            root = std::move(other.root);
            other.root = nullptr;
            return *this;
        }
        tree& operator=(const tree& other);

        friend tree make_bool(bool);
        friend tree make_int(int);
        friend tree make_array();
        friend tree make_object();

        void steal(std::unique_ptr<node>* thief) {*thief = std::move(root);}

        bool is_null() const {return root == nullptr;}
        node& operator*() {
            if (root) {
                return *root;
            } else {
                throw std::runtime_error("Tree is empty!");
            }}
        const node& operator*() const {
            if (root) {
                return *root;
            } else {
                throw std::runtime_error("Tree is empty!");
            }}

};

class node {
    protected:
        node() = default;

    public:
        virtual ~node() = default;
        void copied(std::unique_ptr<node>* copy_to) const;

        virtual bool is_bool() const {return false;}
        virtual bool is_int() const {return false;}
        virtual bool is_array() const {return false;}
        virtual bool is_object() const {return false;}

        virtual int size() const {return 0;} 
        virtual bool as_bool() const {return false;}
        virtual int as_int() const {throw std::domain_error("Invalid operation: as_int() not called on a node convertible to int.");}

        virtual node& get(int ) const {throw std::out_of_range("Get called on a leaf node!");}
        virtual tree copy(int ) const {throw std::out_of_range("Copy called on a leaf node!");}

        virtual void set(int , const tree& ) {throw std::domain_error("Invalid operation: set called on a leaf node.");} 
        virtual void take(int , tree& ) {throw std::domain_error("Invalid operation: take called on a leaf node.");} 
        virtual void take(int , tree&& ) {throw std::domain_error("Invalid operation: take called on a leaf node.");} 
};

class node_bool : public node {
    private:
        bool val = false;
    public:
        node_bool() = default;
        node_bool(bool value) : val(value) {}
        node_bool(const node_bool& other) : val(other.val) {}
        node_bool(node_bool&& other) noexcept : val(other.val) {other.val = false;}
        ~node_bool() override = default;
        node_bool& operator=(const node_bool& other) {
            val = other.val;
            return *this;
        }
        node_bool& operator=(node_bool&& other) noexcept {
            val = other.val;
            other.val = false;
            return *this;
        }

        bool is_bool() const override {return true;}
        bool as_bool() const override {return val;}
        int as_int() const override {return static_cast<int>(val);}
};

class node_int : public node {
    private:
        int val = 0;
    public:
        node_int() = default;
        node_int(int value) : val(value) {}
        node_int(const node_int& other) : val(other.val) {}
        node_int(node_int&& other) noexcept : val(other.val) {other.val = 0;}
        ~node_int() override = default;
        node_int& operator=(const node_int& other) {
            val = other.val;
            return *this;
        }
        node_int& operator=(node_int&& other) noexcept {
            val = other.val;
            other.val = 0;
            return *this;
        }

        bool is_int() const override {return true;}
        bool as_bool() const override {return val > 0;}
        int as_int() const override {return val;}
};

class node_array : public node {
    private:
        std::vector<std::unique_ptr<node>> vals;

    public:
        node_array() = default;
        node_array(const node_array& other) {
            for (const auto& val : other.vals) {
                if (val == nullptr) continue;
                vals.push_back(nullptr);
                (*val).copied(&vals.back());
            }
        }
        node_array(node_array&& other) noexcept {
            for (auto& val : other.vals){
                if (val == nullptr) vals.push_back(nullptr);
                vals.push_back(std::move(val));
            }
            other.vals.clear();
        }
        ~node_array() override {
            vals.clear();
        }
        node_array& operator=(const node_array& other) {
            vals.clear();
            for (const auto& val : other.vals) {
                if (val == nullptr) continue;
                vals.push_back(nullptr);
                (*val).copied(&vals.back());
            }
            return *this;
        }
        node_array& operator=(node_array&& other) noexcept {
            vals.clear();
            for (auto& val : other.vals){
                if (val == nullptr) vals.push_back(nullptr);
                vals.push_back(std::move(val));
            }
            other.vals.clear();
            return *this;
        }

        bool is_array() const override {return true;}
        int size() const override {
            int ans = 0;
            for (const auto& val : vals){
                if (val != nullptr) ans++;
            }    
            return ans;
        }
        bool as_bool() const override {return size() > 0;}

        node& get(int idx) const override {
            if (static_cast<size_t>(idx) >= vals.size() || vals[idx] == nullptr) throw std::out_of_range("Get called with index out of range!");
            return *vals[idx];
        }
        tree copy(int idx) const override {
            if (static_cast<size_t>(idx) >= vals.size() || vals[idx] == nullptr) throw std::out_of_range("Copy called with index out of range!");
            std::unique_ptr<node> copy;
            vals[idx]->copied(&copy);
            return {std::move(copy)};
        }

        void set(int idx, const tree& t) override {
            if (static_cast<size_t>(idx) < vals.size()) {
                (*t).copied(&vals[idx]);
                return;
            }
            size_t vals_ctr = vals.size();
            for (size_t i = vals_ctr; i <= static_cast<size_t>(idx); i++){
                vals.push_back(nullptr);
            }
            if (!t.is_null()) (*t).copied(&vals[idx]);
        }

        void take(int idx, tree& t) override {
            if (static_cast<size_t>(idx) < vals.size()) {
                t.steal(&vals[idx]);
                return;
            }
            size_t vals_ctr = vals.size();
            for (size_t i = vals_ctr; i <= static_cast<size_t>(idx); i++){
                vals.push_back(nullptr);
            }
            t.steal(&vals[idx]);
        }
        
        void take(int idx, tree&& t) override {
            if (static_cast<size_t>(idx) < vals.size()) {
                t.steal(&vals[idx]);
                return;
            }
            size_t vals_ctr = vals.size();
            for (size_t i = vals_ctr; i <= static_cast<size_t>(idx); i++){
                vals.push_back(nullptr);
            }
            t.steal(&vals[idx]);
        }
};

class node_object : public node {
    private:
        std::map<int, std::unique_ptr<node>> vals;
    public:
        node_object() = default;
        node_object(const node_object& other) {
            for (const auto& pairing : other.vals) {
                int key = pairing.first;
                const auto& ptr = pairing.second;
                if (ptr == nullptr) continue;
                (*ptr).copied(&vals[key]);
            }
        }
        node_object(node_object&& other) noexcept {
            for (const auto& pairing : other.vals) {
                int key = pairing.first;
                const auto& ptr = pairing.second;
                if (ptr == nullptr) continue;
                vals[key] = std::move(other.vals.at(key));
            }
            other.vals.clear();
        }
        ~node_object() override {
            vals.clear();
        }
        node_object& operator=(const node_object& other) {
            vals.clear();
            for (const auto& pairing : other.vals) {
                int key = pairing.first;
                const auto& ptr = pairing.second;
                if (ptr == nullptr) continue;
                (*ptr).copied(&vals[key]);
            }
            return *this;
        }
        node_object& operator=(node_object&& other) noexcept {
            vals.clear();
            for (const auto& pairing : other.vals) {
                int key = pairing.first;
                const auto& ptr = pairing.second;
                if (ptr == nullptr) continue;
                vals[key] = std::move(other.vals.at(key));
            }
            other.vals.clear();
            return *this;
        }

        bool is_object() const override {return true;}
        int size() const override {
            int ans = 0;
            for (const auto& val : vals){
                const auto& ptr = val.second;
                if (ptr != nullptr) ans++;
            }    
            return ans;
        }
        bool as_bool() const override {return size() > 0;}

        node& get(int idx) const override {
            if (!vals.contains(idx) || vals.at(idx) == nullptr) throw std::out_of_range("Get called with index out of range!");
            return *vals.at(idx);
        }

        tree copy(int idx) const override {
            if (!vals.contains(idx) || vals.at(idx) == nullptr) throw std::out_of_range("Copy called with index out of range!");
            std::unique_ptr<node> copy;
            vals.at(idx)->copied(&copy);
            return {std::move(copy)};
        }

        void set(int idx, const tree& t) override {
            if (t.is_null())    vals[idx] = nullptr;
            else                (*t).copied(&vals[idx]);
        }

        void take(int idx, tree& t) override {
            if (t.is_null()) vals[idx] = nullptr;
            t.steal(&vals[idx]);
        }

        void take(int idx, tree&& t) override {
            t.steal(&vals[idx]);
        }
};


void node::copied(std::unique_ptr<node>* copy_to) const {
    if (is_bool()){
        *copy_to = std::make_unique<node_bool>(dynamic_cast<const node_bool&>(*this));
    }
    if (is_int()){
        *copy_to = std::make_unique<node_int>(dynamic_cast<const node_int&>(*this));
    }
    if (is_array()){
        *copy_to = std::make_unique<node_array>(dynamic_cast<const node_array&>(*this));
    }
    if (is_object()){
        *copy_to = std::make_unique<node_object>(dynamic_cast<const node_object&>(*this));
    }
}

tree::tree(const tree& other){
    std::cout << "Copy constructor\n";
    if (other.root != nullptr) other.root->copied(&root);
}
tree& tree::operator=(const tree& other){
    std::cout << "Copy assignement\n";
    root = nullptr;
    if (other.root == nullptr) return *this;
    other.root->copied(&root);
    return *this;
}


tree make_bool(bool init = false) {
    tree new_t;
    new_t.root = std::make_unique<node_bool>(init);
    return new_t;
}

tree make_int(int init = 0) {
    tree new_t;
    new_t.root = std::make_unique<node_int>(init);
    return new_t;
}

tree make_array() {
    tree new_t;
    new_t.root = std::make_unique<node_array>();
    return new_t;
}

tree make_object() {
    tree new_t;
    new_t.root = std::make_unique<node_object>();
    return new_t;
}

int main()
{
    tree tt = make_bool( true ),
         tf = make_bool(),
         ta = make_array(),
         to = make_object();

    const tree &c_tt = tt,
               &c_ta = ta,
               &c_to = to;

    auto &na = *ta;
    const auto &c_na = *c_ta;
    auto &no = *to;
    const auto &c_no = no;

    assert( (*c_tt).as_bool() );
    assert( !(*tf).as_bool() );
    assert( !c_na.as_bool() );

    na.set( 0, ta );
    na.take( 1, make_bool() );

    assert( !ta.is_null() );
    assert( !c_ta.is_null() );
    assert( !c_to.is_null() );

    no.set( 1, ta );
    na.take( 1, to );

    assert( to.is_null() );
    assert( !(*ta).get( 0 ).as_bool() );
    assert( !(*c_ta).get( 0 ).as_bool() );
    assert( c_no.get( 1 ).size() == 2 );

    assert(((*(no.copy(1))).size() == 2));
    assert(((*(na.copy(1))).size() == 1));
    
    tree t;
    t = make_object();


    std::cout << "Done";
    // what remains untested: array::copy, object::copy,
    // object::take, 

    return 0;
}

// clang-tidy: -clang-analyzer-cplusplus.Move
