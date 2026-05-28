#include <cassert>
#include <vector>
#include <cmath>
#include <memory>
#include <algorithm>
#include <tuple>
#include <iostream>



void print_int_vector(std::vector<int> vec){
    std::cout << "Vector of size " << vec.size() << ":";
    for (int vert : vec) {
        std::cout << " " << vert; 
    }
    std::cout << "\n";
}

/* V této úloze budete programovat jednoduchou hru, ve které se ve
 * volném třírozměrném prostoru pohybují robotické entity tří barev:
 *
 *  1. červený robot (třída ‹robot_red›):
 *     
 *     ◦ není-li uzamčený a na hrací ploše je alespoň jeden cizí
 *       zelený robot, uzamkne se na ten nejbližší, jinak stojí na
 *       místě,
 *     ◦ je-li na nějaký robot uzamčený, přibližuje se přímo k němu
 *       (tzn. směr pohybu je vždy v aktuálním směru tohoto robotu),
 *     
 *  2. zelený robot (třída ‹robot_green›):
 *     
 *     ◦ je-li nějaký cizí modrý robot ve vzdálenosti do 10 metrů,
 *       směruje přímo k tomu nejbližšímu,
 *     ◦ je-li nejbližší takový robot dále než 10 metrů, zelený
 *       robot se teleportuje do místa, které leží na jejich
 *       spojnici, 8 metrů od cílového robotu na jeho «vzdálenější»
 *       straně,
 *     ◦ jinak stojí na místě.
 *     
 *  3. modrý robot (třída ‹robot_blue›):
 *     
 *     ◦ směruje k nejbližšímu cizímu červenému robotu, existuje-li
 *       nějaký,
 *     ◦ jinak se «poloviční rychlostí» pohybuje po přímce ve směru,
 *       který měl naposledy,
 *     ◦ na začátku hry je otočen směrem k začátku souřadnicového
 *       systému (je-li přímo v počátku, chování není určeno).
 *
 * Roboty se pohybují rychlostí 15 m/s. Dostanou-li se dva roboty
 * různých barev a různých vlastníků do vzdálenosti menší než jeden
 * metr, jeden z nich zanikne podle pravidla:
 *
 *  • červený vítězí nad zeleným,
 *  • zelený vítězí nad modrým a konečně
 *  • modrý vítězí nad červeným.
 *
 * Hra jako celek nechť je zapouzdřená ve třídě ‹game›. Bude mít
 * tyto metody:
 *
 *  • metoda ‹tick› posune čas o 1/60 sekundy, a provede tyto akce:
 *    
 *    a. všechny roboty se posunou na své nové pozice «zároveň»,
 *       tzn. dotáže-li se nějaký robot na aktuální pozici jiného
 *       robotu, dostane souřadnice, které měl tento na konci
 *       předchozího tiku,
 *    b. vzájemné ničení robotů, které proběhne opět zároveň –
 *       sejdou-li se v dostatečné blízkosti roboty všech tří barev,
 *       zaniknou všechny.
 *    
 *  • metoda ‹run› simuluje hru až do jejího konce,
 *    
 *    ◦ tzn. do chvíle, kdy nemůže zaniknout žádný další robot a
 *    ◦ vrátí dvojici (počet tiků, hráči),
 *    ◦ kde „hráči“ je vektor identifikátorů hráčů, seřazený podle
 *      počtu zbývajících robotů; je-li více hráčů se stejným počtem
 *      robotů, první bude ten s větším počtem červených, dále
 *      zelených a nakonec modrých robotů; je-li stále hráčů více,
 *      budou uspořádáni podle svého identifikátoru,
 *      
 *  • metody ‹add_X› pro ‹X› = ‹red›, ‹green› nebo ‹blue›, které
 *    přidají do hry robota odpovídající barvy, a které mají dva
 *    parametry:
 *    
 *    ◦ počáteční pozici, jako trojici hodnot typu ‹double› (zadané
 *      v metrech v kartézské soustavě),
 *    ◦ nenulový celočíselný identifikátor hráče-vlastníka.
 *
 * Poznámka ke srovnávání vzdáleností: při použití aritmetiky
 * s plovoucí desetinnou čárkou vznikají nepřesnosti a tyto se mohou
 * do jisté míry kumulovat. Proto je-li nějaký robot o nejvýše ⟦ε =
 * 10⁻³⟧ metrů vzdálenější než ten nejbližší, budeme je považovat za
 * stejně vzdálené. Za nejbližší ze všech těchto „stejně vzdálených“
 * pak vybereme ten, který byl do hry přidán jako první.
 *
 * Z podobného důvodu volíme v testech startovní pozice tak, aby na
 * očekávané trajektorii nedošlo k situaci, kdy bude vzdálenost
 * relevantních robotů v intervalu ⟦(1 - 10⁻⁶, 1 + 10⁻⁶)⟧. */

struct robot_red;
struct robot_green;
struct robot_blue;

struct game;

struct position {
    public:
        double x;
        double y;
        double z;

        position(double x, double y, double z) : x(x), y(y), z(z) {}
        position(std::tuple<double, double, double> pos) : x(std::get<0>(pos)), y(std::get<1>(pos)), z(std::get<2>(pos)) {}

        double distance(const position& other) const {
            return std::sqrt(std::pow(other.x - x, 2) + std::pow(other.y - y, 2) + std::pow(other.z - z, 2));
        }
        position operator/(double val) const {
            return position{x / val, y / val, z / val};
        }
        position operator*(double val) const {
            return position{x * val, y * val, z * val};
        }
        void operator+=(const position &other){
            x += other.x;
            y += other.y;
            z += other.z;
        }
        position operator+(const position &other) const {
            return position{x + other.x, y + other.y, z + other.z};
        }
        position operator-(const position &other) const {
            return position{x - other.x, y - other.y, z - other.z};
        }

        void print() const {
            std::cout << "Position: ";
            std::cout << " " << x;
            std::cout << " " << y;
            std::cout << " " << z;
            std::cout << "\n";
        }

        bool operator==(double zero){ // purely for comparison with zero
            if (zero != 0) return false;
            if (x == 0 && y == 0 && z == 0) return true;
            return false;
        }

};

struct robot{
    protected:
        mutable robot* locked_onto = nullptr;
        std::unique_ptr<position> staged_pos = nullptr;
        bool mark_del = false;
        
        double distance(const robot& other) const {
            return pos.distance(other.pos);
        }

        void move_towards(const robot& other) {
            move_towards(other.pos);
        }

        void move_towards(const position& dest) {
            move_towards(dest, 0.25);
            
        }

        void move_towards(const position& dest, double dist){
            // if (pos.distance(dest) == 0) {
            //     staged_pos = std::make_unique<position>(pos);
            //     return;
            // }
            double coeff = pos.distance(dest) / dist;
            staged_pos = std::make_unique<position>(pos.distance(dest) ? (pos  + (dest - pos) / coeff) : pos);
            // std::cout << "Current ";
            // pos.print();
            // std::cout << "Staged ";
            // staged_pos->print();

        }

        bool lock_target(const std::vector<std::unique_ptr<robot>> &robots, int find_color) {
            if (locked_onto || robots.empty()) return false;
            bool none_yet = true;
            double smallest_dist = 0;
            for (const std::unique_ptr<robot>& other : robots){
                if (other->color != find_color || other->player == player) continue;

                double new_dist = distance(*other);
                
                if (none_yet || new_dist < smallest_dist){
                    none_yet = false;
                    smallest_dist = new_dist;
                    locked_onto = other.get();
                }
            }
            return true;
        }


    public:
        position pos;
        int color = -1;
        int player;
        robot(double x, double y, double z, int p) : pos(position{x, y, z}), player(p) {};
        robot(std::tuple<double, double, double> location, int p) : pos(position{location}), player(p) {};
        robot(position location) : pos(location) {};
        virtual ~robot() = default;
        virtual void move(const std::vector<std::unique_ptr<robot>> &robots) = 0;
        

        bool will_lose(robot* other){ // returns if this robot lost
            return (color != (other->color - 1 % 3));
        }

        bool to_fight() const {
            // if (locked_onto != nullptr) {
            //     pos.print();
            //     locked_onto->pos.print();
            //    // std::cout << "Hunter: " << color << ":" << player << " Hunter-Hunted distance: " << pos.distance(locked_onto->pos) << " Hunted: " << locked_onto->color << ":" << locked_onto->player << "\n";
            // }
            if (locked_onto == nullptr || std::fabs(pos.distance(locked_onto->pos)) > 1 + 1e-6) return false;
            locked_onto->mark_del = true;
            locked_onto = nullptr;
            return true;
        }

        bool to_del(){
            // std::cout << this << " marked for deletion - " << mark_del << "\n";
            if (locked_onto != nullptr && locked_onto->mark_del){
                locked_onto = nullptr;
            }
            return mark_del;
        }

        bool update(){
            if (staged_pos == nullptr) return false;
            double dist = pos.distance(*staged_pos);
            pos = *staged_pos;
            staged_pos = nullptr;
            return std::fabs(dist) > 1e-6;
        }
};

void print_robot_vector(std::vector<robot*> vec){
   // std::cout << "Vector of size " << vec.size() << ":";
    for (const robot* bot : vec) {
        bot->pos.print();
        // std::cout << " " << bot->pos; 
    }
   // std::cout << "\n";
}

struct robot_red : public robot {
    public:
        robot_red(double x, double y, double z, int p) : robot(x, y, z, p) {color = 0;}
        robot_red(std::tuple<double, double, double> pos, int p) : robot(pos, p) {color = 0;}
        ~robot_red() override = default;

        void move(const std::vector<std::unique_ptr<robot>> &robots) override {
            // pos.print();
            lock_target(robots, (color + 1) % 3);
            if (!locked_onto) return;
            move_towards(*locked_onto);
            // staged_pos->print();
        }

};

struct robot_green : public robot {
    public:
        robot_green(double x, double y, double z, int p) : robot(x, y, z, p) {color = 1;}
        robot_green(std::tuple<double, double, double> pos, int p) : robot(pos, p) {color = 1;}
        ~robot_green() override = default;

        void move(const std::vector<std::unique_ptr<robot>> &robots) override {
            lock_target(robots, (color + 1) % 3);
            if (!locked_onto) return;
            if (distance(*locked_onto) > 10) {
                move_towards(locked_onto->pos, pos.distance(locked_onto->pos) + 8);
                // staged_pos->print();
                return;
            }
            move_towards(*locked_onto);
            // pos.print();
            // staged_pos->print();
        }
};

struct robot_blue : public robot {
    private:
        std::unique_ptr<position> last_change = std::make_unique<position>(0, 0, 0);
    public:
        robot_blue(double x, double y, double z, int p) : robot(x, y, z, p) {color = 2;}
        robot_blue(std::tuple<double, double, double> pos, int p) : robot(pos, p) {color = 2;}
        ~robot_blue() override = default;

        void move(const std::vector<std::unique_ptr<robot>> &robots) override {
            lock_target(robots, (color + 1) % 3);
            if      (locked_onto != nullptr )   move_towards(*locked_onto);
            else if (!(*last_change == 0)   )   staged_pos = std::make_unique<position>(pos + *last_change / 2);
            else if (!(pos == 0)            )   move_towards(position{0, 0, 0}, 0.125);
            else                                return;

            position change = (*staged_pos - pos) * (locked_onto != nullptr ? 1 : 2);
            last_change = std::make_unique<position>(change.x, change.y, change.z);
        }

};
/* Hra jako celek nechť je zapouzdřená ve třídě ‹game›. Bude mít
* tyto metody:
*
*  • metoda ‹tick› posune čas o 1/60 sekundy, a provede tyto akce:
*    
*    a. všechny roboty se posunou na své nové pozice «zároveň»,
*       tzn. dotáže-li se nějaký robot na aktuální pozici jiného
*       robotu, dostane souřadnice, které měl tento na konci
*       předchozího tiku,
*    b. vzájemné ničení robotů, které proběhne opět zároveň –
*       sejdou-li se v dostatečné blízkosti roboty všech tří barev,
*       zaniknou všechny.
*    
*  • metoda ‹run› simuluje hru až do jejího konce,
*    
*    ◦ tzn. do chvíle, kdy nemůže zaniknout žádný další robot a
*    ◦ vrátí dvojici (počet tiků, hráči),
*    ◦ kde „hráči“ je vektor identifikátorů hráčů, seřazený podle
*      počtu zbývajících robotů; je-li více hráčů se stejným počtem
*      robotů, první bude ten s větším počtem červených, dále
*      zelených a nakonec modrých robotů; je-li stále hráčů více,
*      budou uspořádáni podle svého identifikátoru,
*      
*  • metody ‹add_X› pro ‹X› = ‹red›, ‹green› nebo ‹blue›, které
*    přidají do hry robota odpovídající barvy, a které mají dva
*    parametry:
*    
*    ◦ počáteční pozici, jako trojici hodnot typu ‹double› (zadané
*      v metrech v kartézské soustavě),
*    ◦ nenulový celočíselný identifikátor hráče-vlastníka.
*
* Poznámka ke srovnávání vzdáleností: při použití aritmetiky
* s plovoucí desetinnou čárkou vznikají nepřesnosti a tyto se mohou
* do jisté míry kumulovat. Proto je-li nějaký robot o nejvýše ⟦ε =
* 10⁻³⟧ metrů vzdálenější než ten nejbližší, budeme je považovat za
* stejně vzdálené. Za nejbližší ze všech těchto „stejně vzdálených“
* pak vybereme ten, který byl do hry přidán jako první.
*
* Z podobného důvodu volíme v testech startovní pozice tak, aby na
* očekávané trajektorii nedošlo k situaci, kdy bude vzdálenost
* relevantních robotů v intervalu ⟦(1 - 10⁻⁶, 1 + 10⁻⁶)⟧. */

struct player {
    private:
        static int cur_id;
    public:
        int id;
        std::vector<robot*> robots;
    
        player(std::vector<robot*> new_robots) : id(cur_id++), robots(new_robots) {};
        player(int new_id, std::vector<robot*> new_robots) : id(new_id), robots(new_robots) {cur_id = new_id++;}; //enable the binary search with this
        player(robot* new_robot) : id(cur_id++), robots({new_robot}) {};
        player(int new_id, robot* new_robot) : id(new_id), robots({new_robot}) {cur_id = new_id++;};

        bool operator<(const player& other) const {
            // print_robot_vector(robots);
            // print_robot_vector(other.robots);
            if (robots.size() != other.robots.size()) 
                return robots.size() < other.robots.size();
            for (int i = 0; i < 3; i++){
                if (this->color_cnt(i) != other.color_cnt(i)) 
                    return this->color_cnt(i) != other.color_cnt(i);
            }
            return id > other.id;
        }

        size_t color_cnt(int color) const{
            size_t count = 0;
            for (robot* cur : robots){
                if (cur->color == color) count++;
            }
            return count;
        }
};

int player::cur_id = 0;

struct game {
    private:
        std::vector<std::unique_ptr<robot>> robots;
        std::vector<std::unique_ptr<player>> players;

        void add(int player_id){
            // std::cout << "Robot at " << robots.back().get()->pos.x << ":" << robots.back().get()->pos.y << ":" << robots.back().get()->pos.z << " was added fine\n";
            auto found_it = std::find_if(players.begin(), players.end(), [player_id](const std::unique_ptr<player>& cur){ return cur->id == player_id; });
            // std::cout << "Looking for player " << player_id << "\n";
            if (found_it == players.end()) {
                players.push_back(std::make_unique<player>(player_id, robots.back().get()));
                return;
            }
            std::unique_ptr<player>& change_player = *found_it;
            // std::cout << "Change player " << change_player->id << "\n";
            change_player->robots.push_back(robots.back().get());
        }
    public:
        bool tick() {
            for (const std::unique_ptr<robot>& cur : robots){
                // std::cout << "Robot " << cur.get() << " now at " << cur->pos.x << ":" << cur->pos.y << ":" << cur->pos.z << " geting ready\n";
                cur->move(robots);
               // std::cout << "Robot at " << cur->pos.x << ":" << cur->pos.y << ":" << cur->pos.z << " got ready\n";
            }
            bool will_change = false;
           // std::cout << "Robots ready to be moved\n";
            for (const std::unique_ptr<robot>& cur : robots){
                will_change = cur->update() || will_change;
                // std::cout << "Robot " << cur.get() << " has new position: " << cur->pos.x << ":" << cur->pos.y << ":" << cur->pos.z << "\n";
            }
           // std::cout << "Robots moved\n";
            for (const std::unique_ptr<robot>& cur : robots){
                cur->to_fight();
            }
           // std::cout << "Robots fought\n";
            for (const std::unique_ptr<player>& cur : players){
                cur->robots.erase(std::remove_if(
                    cur->robots.begin(),
                    cur->robots.end(),
                    [](robot* cur_robot) {
                        return cur_robot->to_del();
                    }
                    ), cur->robots.end());
            }
           // std::cout << "Robots removed from player vectors\n";
            robots.erase(std::remove_if(
                robots.begin(),
                robots.end(),
                [](const std::unique_ptr<robot>& cur) {
                    return cur->to_del();
                }
                ), robots.end());
           // std::cout << "Robots removed entirely\n";
           return will_change;
        }

        std::tuple<int, std::vector<int>> run(){
            // currently a wrong fix - the check has to be independent from tick(), else the tick count get wrong
            size_t tick_cnt = 0;
            bool changed = true;
            while (can_continue() && changed){
                // std::cout << "Tick " << tick_cnt << ": " << " Robots: " << robots.size() << " Players: " << players.size() << "\n";
                changed = tick();
                // std::cout << "Tick happened\n";
                tick_cnt++;
            }
            
            std::sort(
                players.rbegin(),
                players.rend(),
                [](const auto& a, const auto& b) {return *a < *b;}
            );
          // std::cout << "Players sorted\n";
            std::vector<int> ans;
            for (const std::unique_ptr<player>& cur : players){
                ans.push_back(cur->id);
               // std::cout << "Player " << cur->id << " Robot count: " << cur->robots.size() << std::endl;
            }
            std::cout << "Tick count: " << tick_cnt << " Ans: ";
            // print_int_vector(ans);
            return {tick_cnt, ans};
        }

        bool can_continue(){
            int prev_clr_cnt = 0;
            for (const auto& player : players) {
                int cur_clr_cnt = 0;
                for (const auto& cur_bot : player->robots){
                    cur_clr_cnt |= 1 << cur_bot->color;
                }
                if (((prev_clr_cnt & 1) && (cur_clr_cnt & 6)) || ((prev_clr_cnt & 2) && (cur_clr_cnt & 5)) || ((prev_clr_cnt & 4) && (cur_clr_cnt & 3))) {
                    return true;
                }
                prev_clr_cnt |= cur_clr_cnt;
            }
            return false;
            // změnit tak, aby to procházelo robotama hráčů
            // for (const std::unique_ptr<robot>& cur : robots){
            //     // std::cout << (color_cnt & 1) + ((color_cnt & 2) >> 1) + ((color_cnt & 4) >> 2) << "\n";
            //     if ((color_cnt & 1) + ((color_cnt & 2) >> 1) + ((color_cnt & 4) >> 2) >= 2) return true;
            // } 
            // return false;
        }

        void add_red(std::tuple<double, double, double> location, int player)   {
            robots.push_back(std::make_unique<robot_red>(location, player));
            add(player);
        }
        void add_green(std::tuple<double, double, double> location, int player)   {
            robots.push_back(std::make_unique<robot_green>(location, player));
            add(player);
        }
        void add_blue(std::tuple<double, double, double> location, int player)   {
            robots.push_back(std::make_unique<robot_blue>(location, player));
            add(player);
        }
};

int main()
{
    game g;

    std::cout << "Initiation\n";
    auto [ ticks, players ] = g.run();
    std::cout << "Run\n";
    assert( ticks == 0 );
    assert( players.empty() );

    
    std::cout << "Initial ticks and players fit\n";

    g.add_red( { -5, 0, 0 }, 1 );
    g.add_red( {  5, 0, 0 }, 1 );
    g.add_red( {  0, 0, 0 }, 2 );

    std::cout << "Robots added\n";

    std::tie( ticks, players ) = g.run();
    std::cout << "Run\n";
    assert( ticks == 0 );
    assert(( players == std::vector{ 1, 2 } ));
    std::cout << "First proper ticks and players fit\n";

    g.add_green( {  9.6, 0, 0 }, 2 );
    g.add_green( { -9.6, 0, 0 }, 2 );

    std::cout << "Robots added\n";

    std::tie( ticks, players ) = g.run();
    assert(( players == std::vector{ 1, 2 } ));
    assert( ticks == 15 );

    game botssss;
    botssss.add_green( { -117, -1, -1 }, 0 ) ; 
    botssss.add_blue( { 1, -1, 0 }, 1 ) ;
    std::tuple<int, std::vector<int>> expectedd  =  { 52, { 0, 1 } } ;
    assert (botssss.run() == expectedd);
    
    game botsss;
    botsss.add_red( { 15, 0, 0 }, 3 ) ;
    botsss.add_red( { -15, 0, 0 }, 2 ) ;
    botsss.add_green( { 15, 0, 0 }, 3 ) ;
    botsss.add_green( { -15, 0, 0 }, 2 ) ;
    botsss.add_blue( { 15, 0, 0 }, 1 ) ;
    botsss.add_blue( { -15, 0, 0 }, 1 ) ;
    std::tuple<int, std::vector<int>> expected  =  {1, { 2, 3, 1 }} ;
    assert (botsss.run() == expected);

    game botss;
    botss.add_green( { 15.2, 0, 0 }, 1 ) ;
    botss.add_green( { -15.2, 0, 0 }, 2 ) ;
    botss.add_blue( { 15.3, 0, 0 }, 1 ) ;
    botss.add_blue( { -15.1, 0, 0 }, 2 ) ;
    botss.add_red( { 15.1, 0, 0 }, 1 ) ;
    botss.add_red( { -15.3, 0, 0 }, 2 ) ;
    std::cout << "Bots added\n";
    botss.run();

    
    game bots;
    bots.add_red( { 150.1, 0, 0 }, 1 ) ;
    bots.add_red( { -150.1, 0, 0 }, 2 ) ;
    bots.add_green( { 150.1, 0, 0 }, 1 ) ;
    bots.add_green( { -150.1, 0, 0 }, 2 ) ;
    bots.add_blue( { 150.1, 0, 0 }, 1 ) ;
    bots.add_blue( { -150.1, 0, 0 }, 2 ) ;
    
    std::tie( ticks, players ) = bots.run();
    std::cout << ticks << ": ";
    assert(( players == std::vector{ 1, 2 } ));
    assert( ticks == 1211 );

    std::cout << "Done\n";
    return 0;
}
