#include "active_people.h"

#include <iostream>

int main() {
    std::cout << "static values:\n";
    Active_people::printCount();
    std::cout << Active_people::class_name << "\n\n";

    std::cout << "Active_people creation:\n";
    Active_people my_first_person("Dolgih Alexander", 30, "rare", 90, 10, 20, 30);
    std::cout << my_first_person << '\n';
    Active_people::printCount();
    std::cout << my_first_person << '\n';

    std::cout << "Second person:\n";
    Active_people my_second_person{my_first_person};
    std::cout << my_second_person << '\n';
    my_second_person.setScore(0, 22);
    my_first_person.setScore(0, 11);
    std::cout << my_second_person << '\n';

    {
        std::cout << " inside {}\n";
        Active_people my_second_person{my_first_person};
        std::cout << my_second_person << '\n';
        my_second_person.setScore(1, 30);
        my_first_person.setScore(1, 40);
        std::cout << my_second_person << '\n';
    }

    std::cout << " outside {}\n";
    std::cout << my_second_person << '\n';

    return 0;
}
