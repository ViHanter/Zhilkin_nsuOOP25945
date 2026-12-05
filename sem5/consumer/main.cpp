#include <iostream>

#include "hypo.h"

int main() {
    std::cout << "consumer linked against embedded libmy_lib.so\n";
    std::cout << "Hypo::hypotenuse(3, 4) = " << Hypo::hypotenuse(3, 4) << "\n";
    std::cout << "Hypo::hypotenuse(5.0, 12.0) = " << Hypo::hypotenuse(5.0, 12.0) << "\n";
    std::cout << "Mod_Hypo::hypotenuse(3, 4) = " << Mod_Hypo::hypotenuse(3, 4) << "\n";
    return 0;
}
