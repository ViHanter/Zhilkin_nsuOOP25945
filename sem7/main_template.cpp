#include "entity.h"

#include <iostream>

int main() {
    std::cout << "\n7.6 int\n";
    {
        Entity<int> a("Sword", 40, 100, 10, 20, 30);
        Entity<int> b(a);
        Entity<int> c;
        c = a;

        std::cout << a << '\n';
        std::cout << b << '\n';
        std::cout << c << '\n';
        std::cout << "Entity<int> alive=" << Entity<int>::getObjectsCount()
                  << '\n';
    }
    std::cout << "--- after scope, Entity<int> alive="
              << Entity<int>::getObjectsCount() << "\n\n";

    std::cout << "7.6 double\n";
    {
        Entity<double> d("Shield", 12.5, 80.0, 5.0, 6.5, 7.25);
        std::cout << d << '\n';
        std::cout << "Entity<double> alive=" << Entity<double>::getObjectsCount() << '\n';
    }
    std::cout << "--- after scope, Entity<double> alive="
              << Entity<double>::getObjectsCount() << "\n";

    return 0;
}
