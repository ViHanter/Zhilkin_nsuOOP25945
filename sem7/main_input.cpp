#include "active_people.h"

#include <iostream>
#include <stdexcept>
#include <string>

int main() {
    std::cout << "7.4\n";
    std::cout << "Enter: name, rarity, age, health, score0, score1, score2>\n";
    std::cout << "Example: Lesha rare 19 90 10 20 30\n";

    while (true) {
        std::string name;
        std::string rarity;
        int age = 0;
        int health = 0;
        int score0 = 0;
        int score1 = 0;
        int score2 = 0;

        std::cout << "> ";
        if (!(std::cin >> name >> rarity >> age >> health >> score0 >> score1 >>
              score2)) {
            std::cout << "No more input, bye.\n";
            break;
        }

        try {
            Active_people p(name, age, rarity, health, score0, score1, score2);
            std::cout << "OK: " << p << '\n';
            break;
        } catch (const std::invalid_argument& e) {
            std::cout << "Invalid data: " << e.what() << '\n';
            std::cout << "Please fix the values and try again.\n";
        }
    }

    return 0;
}
