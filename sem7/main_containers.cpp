#include "active_people.h"

#include <iostream>
#include <list>
#include <set>
#include <vector>

namespace {
struct ById {
    bool operator()(const Active_people& a, const Active_people& b) const {
        return a.getId() < b.getId();
    }
};
}  // namespace

int main() {
    std::cout << "7.3 (5 objects)\n";
    {
        std::vector<Active_people> v;
        for (int i = 0; i < 5; ++i) {
            v.emplace_back("Hero" + std::to_string(i), 20 + i);
        }
        std::cout << "vector: size=" << v.size()
                  << ", alive=" << Active_people::getObjectsCount() << '\n';
    }
    std::cout << "after vector, alive=" << Active_people::getObjectsCount()
              << "\n\n";

    std::cout << "7.3 (4 objects)\n";
    {
        std::list<Active_people> l;
        for (int i = 0; i < 4; ++i) {
            l.emplace_back("Mage" + std::to_string(i), 30 + i, "epic");
        }
        std::cout << "list: size=" << l.size()
                  << ", alive=" << Active_people::getObjectsCount() << '\n';
    }
    std::cout << "after list, alive=" << Active_people::getObjectsCount()
              << "\n\n";

    std::cout << "7.3 (4 objects, ordered by id)\n";
    {
        std::set<Active_people, ById> s;
        for (int i = 0; i < 4; ++i) {
            s.emplace("Rogue" + std::to_string(i), 40 + i, "legendary");
        }
        std::cout << "set: size=" << s.size()
                  << ", alive=" << Active_people::getObjectsCount() << '\n';
    }
    std::cout << "after set, alive=" << Active_people::getObjectsCount()
              << "\n";

    return 0;
}
