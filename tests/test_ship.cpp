// test_ship.cpp — можно собрать отдельно
#include "Ship.h"
#include <cassert>
#include <iostream>

int main() {
    // Горизонтальный трёхпалубник из (2,5) в (4,5)
    Ship s(Coordinate{2, 5}, Coordinate{4, 5});
    assert(s.size() == 3);
    assert(s.begin() == (Coordinate{2, 5}));
    assert(s.end()   == (Coordinate{4, 5}));
    assert(s.orientation() == Orientation::Horizontal);
    assert(s.occupies(3, 5));
    assert(!s.occupies(2, 6));

    assert(s.hit(Coordinate{3, 5}) == true);   // попадание
    assert(s.hit(Coordinate{3, 5}) == true);   // повторное — true, но hits не растёт
    assert(s.hitsCount() == 1);
    assert(s.isDamaged());
    assert(!s.isSunk());

    assert(s.hit(Coordinate{2, 5}));
    assert(s.hit(Coordinate{4, 5}));
    assert(s.isSunk());
    assert(!s.isAlive());
    assert(!s.isDamaged());

    // Мимо
    assert(s.hit(Coordinate{9, 9}) == false);

    // Вертикальный однопалубник
    Ship one(Coordinate{7, 7}, 1, Orientation::Vertical);
    assert(one.size() == 1);
    assert(one.orientation() == Orientation::Horizontal); // для 1 не важно

    // Некорректные аргументы
    bool threw = false;
    try { Ship bad(Coordinate{0, 0}, Coordinate{5, 5}); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    threw = false;
    try { Ship bad(Coordinate{0, 0}, 5, Orientation::Horizontal); }
    catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    std::cout << "All Ship tests passed\n";
    return 0;
}
