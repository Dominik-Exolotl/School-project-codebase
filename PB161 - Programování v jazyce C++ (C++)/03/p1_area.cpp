#include <cassert>
#include <cmath>
#include <vector>

/* Doplňte definice typů ‹point›, ‹polygon› a ‹circle› tak, abyste
 * pak mohli s jejich pomocí možné implementovat tyto čisté funkce:
 *
 *  • ‹make_polygon›, která přijme jako parametr celé číslo (počet
 *    stran) a dále:
 *    ◦ 2 body (střed a některý vrchol), nebo
 *    ◦ 1 bod (střed) a 1 reálné číslo (poloměr opsané kružnice),
 *  • ‹make_circle› které přijme jako parametry:
 *    ◦ 2 body (střed a bod na kružnici), nebo
 *    ◦ 1 bod a 1 reálné číslo (střed a poloměr),
 *  • ‹area›, které přijme ‹polygon› nebo ‹circle› a vrátí plochu
 *    odpovídajícího útvaru.
 *
 * Typ ‹point› nechť má složky ‹x› a ‹y› (reálná čísla). */

const double PI = acos(-1);
/* straight up evil to not provide trigonometric functions in degrees
   and also not provide PI */
struct point {
    double x;
    double y;

    double distance(point b) const {
        return sqrt(pow(this->x - b.x, 2) + pow(this->y - b.y, 2));
    }

    point midpoint(point b) const {
        return {(this->x + b.x) / 2, (this->y + b.y) / 2};
    }
};

struct polygon { // should be "regular_polygon"
    std::vector<point> vertices;
    point center;

    polygon(int vertex_ctr, point center_inp, double radius, double init_angle = 0) : center(center_inp){
        for (int i = 0; i < vertex_ctr; i++){
            double angle = i * (PI * 2) / vertex_ctr + init_angle;
            vertices.push_back({center.x + radius * cos(angle), center.y + radius * sin(angle)});
        }
    }

    polygon(int vertex_ctr, point center_inp, point vertex)
        : polygon(vertex_ctr, center_inp, center_inp.distance(vertex), atan2(center_inp.x - vertex.x, center_inp.y - vertex.y)) {}//{

    double area() const {
        if (vertices.size() <= 2) return 0.0;
        return static_cast<int>(vertices.size()) * center.distance(vertices[0].midpoint(vertices[1])) * vertices[0].distance(vertices[1]) / 2;
    }
};

struct circle{
    point center;
    double radius;

    circle(point center_inp, double radius_inp) : center(center_inp), radius(radius_inp) {}
    circle(point center_inp, point vertex) : center(center_inp), radius(center_inp.distance(vertex)) {}

    double area() const {
        return PI * pow(radius, 2);
    }
};

auto make_polygon(int vertex_ctr, point center_inp, double radius) {return polygon(vertex_ctr, center_inp, radius);}

auto make_polygon(int vertex_ctr, point center_inp, point vertex) {return polygon(vertex_ctr, center_inp, vertex);}

auto make_circle(point center_inp, double radius) {return circle(center_inp, radius);}
auto make_circle(point center_inp, point vertex) {return circle(center_inp, vertex);}

auto area(polygon poly) {return poly.area();}
auto area(circle circ) {return circ.area();}

int main()
{
    point p00{ .x = 0, .y = 0 },
          p01{ .x = 0, .y = 1 },
          p10{ .x = 1, .y = 0 },
          p11{ .x = 1, .y = 1 },
          p20{ .x = 2, .y = 0 };

    polygon square = make_polygon( 4, p00, std::sqrt( 2 ) );
    assert( std::fabs( area( square ) - 4 ) < .001 );

    polygon hexagon = make_polygon( 6, p00, p01 );
    assert( std::fabs( area( hexagon ) - 2.598 ) < .001 );

    circle c1 = make_circle( p00, p10 );
    circle c2 = make_circle( p00, p20 );
    circle c3 = make_circle( p00, p11 );

    assert( std::fabs( area( c1 ) -     3.1415 ) < .001 );
    assert( std::fabs( area( c2 ) - 4 * 3.1415 ) < .001 );
    assert( std::fabs( area( c3 ) - 2 * 3.1415 ) < .001 );

    return 0;
}
