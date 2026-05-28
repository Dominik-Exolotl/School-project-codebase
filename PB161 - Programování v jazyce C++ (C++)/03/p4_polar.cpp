#include <cmath>
#include <cassert>

/* Vaším úkolem je implementovat typ ‹polar›, který realizuje
 * polární reprezentaci komplexního čísla. Protože tato podoba
 * zjednodušuje násobení a dělení, implementujeme v této úloze právě
 * tyto operace (sčítání jsme definovali v příkladu ‹e2_cartesian›).
 *
 * Krom násobení a dělení nechť je možné pro hodnoty typu polar
 * určit jejich rovnost operátory ‹==› a ‹!=›.  Rovnost
 * implementujte s ohledem na nepřesnost aritmetiky s plovoucí
 * desetinnou čárkou. V tomto příkladě můžete pro reálná čísla (typu
 * ‹double›) místo ‹x == y› použít ‹std::fabs( x - y ) < 1e-10›.
 *
 * Pozor! Argument komplexního čísla je «periodický»: buďto jej
 * normalizujte tak, aby ležel v intervalu ⟦[0, 2π)⟧, nebo
 * zajistěte, aby platilo ‹polar( 1, x ) == polar( 1, x + 2π )›. */

const double PI = acos(-1);

double standardize_angle(double angle){
    double retval = fmod(angle, 2 * PI);
    return retval >= 0 ? retval : retval + 2 * PI;
}

struct polar{
    double radius;
    double angle;

    polar operator*=(polar other){
        this->radius *= other.radius;
        this->angle += other.angle;
        return *this;
    }

    polar operator*(polar other){
        auto copy = *this;
        return copy*= other;
    }

    polar operator/(polar other){
        auto copy = *this;
        return copy*={1 / other.radius, -other.angle};
    }

    bool operator==(polar other){
        if (this->radius == 0.0 && other.radius == 0.0) return true;
        return (std::fabs(standardize_angle(this->angle) - standardize_angle(other.angle))) < 1e-10 &&\
            (std::fabs(this->radius - other.radius) < 1e-10); 
    }

};

polar make_polar( double x, double y) {
    return polar{x, y};
}

int main()
{
    polar zero = make_polar( 0, 0 ),
          one = make_polar( 1, 0 ),
          i = make_polar( 1, 2 * std::atan( 1 ) ),
          minus_one = make_polar( 1, 4 * std::atan( 1 ) );

    assert( zero * one == zero );
    assert( zero * i == zero );
    assert( one * i == i );
    assert( i * i == minus_one );
    assert( i / i == one );
    assert( one / i == minus_one * i );
    assert( minus_one * minus_one == one );
    assert( minus_one / minus_one == one );

    return 0;
}
