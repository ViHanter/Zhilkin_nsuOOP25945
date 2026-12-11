#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

class Active_people {
public:
    using value_type = int;
    static constexpr std::size_t scores_count = 3;
    inline static const std::string class_name = "Active_people";

private:
    inline static int objects_count = 0;
    inline static int next_id = 0;

    const int id;
    std::string name;
    std::string rarity;
    int age;
    int health;
    int* const scores;

    static void validateName(const std::string& value);
    static void validateRarity(const std::string& value);
    static void validateAge(int value);
    static void validateHealth(int value);
    static void validateScore(int value);

    void normalize() const;

public:
    Active_people();
    Active_people(const std::string& name_, int age_,
                  const std::string& rarity_ = "common", int health_ = 100,
                  int score0 = 0, int score1 = 0, int score2 = 0);
    Active_people(const Active_people& p);
    Active_people& operator=(const Active_people& p);
    ~Active_people();

    int getId() const;
    const std::string& getName() const;
    const std::string& getRarity() const;
    int getAge() const;
    int getHealth() const;
    int getScore(std::size_t index) const;
    static int getObjectsCount();
    static const std::string& getClassName();
    static void printCount();

    void setName(const std::string& value);
    void setRarity(const std::string& value);
    void setAge(int value);
    void setHealth(int value);
    void setScore(std::size_t index, int value);
};

std::ostream& operator<<(std::ostream& out, const Active_people& p);
std::istream& operator>>(std::istream& in, Active_people& p);

inline void Active_people::validateName(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("name must not be empty");
    }
}

inline void Active_people::validateRarity(const std::string& value) {
    if (value != "common" && value != "rare" && value != "epic" &&
        value != "legendary") {
        throw std::invalid_argument(
            "rarity must be common|rare|epic|legendary, got '" + value + "'");
    }
}

inline void Active_people::validateAge(int value) {
    if (value < 0 || value > 150) {
        throw std::invalid_argument("age must be in [0, 150], got " +
                                    std::to_string(value));
    }
}

inline void Active_people::validateHealth(int value) {
    if (value < 0 || value > 100) {
        throw std::invalid_argument("health must be in [0, 100], got " +
                                    std::to_string(value));
    }
}

inline void Active_people::validateScore(int value) {
    if (value < 0 || value > 100) {
        throw std::invalid_argument("score must be in [0, 100], got " +
                                    std::to_string(value));
    }
}

inline void Active_people::normalize() const {
    validateName(name);
    validateRarity(rarity);
    validateAge(age);
    validateHealth(health);
    for (std::size_t i = 0; i < scores_count; ++i) {
        validateScore(scores[i]);
    }
}

inline Active_people::Active_people()
    : id(++next_id),
      name("NoName"),
      rarity("common"),
      age(0),
      health(100),
      scores(new int[scores_count]{}) {
    ++objects_count;
    try {
        normalize();
    } catch (...) {
        --objects_count;
        delete[] scores;
        throw;
    }
    std::cout << "[Active_people] default ctor: id=" << id
              << ", count=" << objects_count << '\n';
}

inline Active_people::Active_people(const std::string& name_, int age_,
                                    const std::string& rarity_, int health_,
                                    int score0, int score1, int score2)
    : id(++next_id),
      name(name_),
      rarity(rarity_),
      age(age_),
      health(health_),
      scores(new int[scores_count]{score0, score1, score2}) {
    ++objects_count;
    try {
        normalize();
    } catch (...) {
        --objects_count;
        delete[] scores;
        throw;
    }
    std::cout << "[Active_people] init ctor: id=" << id
              << ", count=" << objects_count << '\n';
}

inline Active_people::Active_people(const Active_people& p)
    : id(++next_id),
      name(p.name),
      rarity(p.rarity),
      age(p.age),
      health(p.health),
      scores(new int[scores_count]) {
    ++objects_count;
    try {
        for (std::size_t i = 0; i < scores_count; ++i) {
            scores[i] = p.scores[i];
        }
        normalize();
    } catch (...) {
        --objects_count;
        delete[] scores;
        throw;
    }
    std::cout << "[Active_people] copy ctor: id=" << id
              << ", count=" << objects_count << '\n';
}

inline Active_people& Active_people::operator=(const Active_people& p) {
    if (this != &p) {
        name = p.name;
        rarity = p.rarity;
        age = p.age;
        health = p.health;
        for (std::size_t i = 0; i < scores_count; ++i) {
            scores[i] = p.scores[i];
        }
        normalize();
    }
    std::cout << "[Active_people] operator=: id=" << id
              << ", count=" << objects_count << '\n';
    return *this;
}

inline Active_people::~Active_people() {
    --objects_count;
    std::cout << "[Active_people] dtor: id=" << id
              << ", count=" << objects_count << '\n';
    delete[] scores;
}

inline int Active_people::getId() const { return id; }

inline const std::string& Active_people::getName() const { return name; }

inline const std::string& Active_people::getRarity() const { return rarity; }

inline int Active_people::getAge() const { return age; }

inline int Active_people::getHealth() const { return health; }

inline int Active_people::getScore(std::size_t index) const {
    return index < scores_count ? scores[index] : 0;
}

inline int Active_people::getObjectsCount() { return objects_count; }

inline const std::string& Active_people::getClassName() { return class_name; }

inline void Active_people::printCount() {
    std::cout << "[Active_people] count=" << objects_count << '\n';
}

inline void Active_people::setName(const std::string& value) {
    validateName(value);
    name = value;
}

inline void Active_people::setRarity(const std::string& value) {
    validateRarity(value);
    rarity = value;
}

inline void Active_people::setAge(int value) {
    validateAge(value);
    age = value;
}

inline void Active_people::setHealth(int value) {
    validateHealth(value);
    health = value;
}

inline void Active_people::setScore(std::size_t index, int value) {
    if (index >= scores_count) {
        throw std::out_of_range("Active_people: score index out of range");
    }
    validateScore(value);
    scores[index] = value;
}

inline std::ostream& operator<<(std::ostream& out, const Active_people& p) {
    out << "[Active_people] id=" << p.getId()
        << " class=" << Active_people::getClassName()
        << " objects=" << Active_people::getObjectsCount()
        << " name=\"" << p.getName() << "\""
        << " rarity=" << p.getRarity()
        << " age=" << p.getAge()
        << " health=" << p.getHealth()
        << " scores=[" << p.getScore(0) << ", " << p.getScore(1) << ", "
        << p.getScore(2) << "]";
    return out;
}

inline std::istream& operator>>(std::istream& in, Active_people& p) {
    std::string name;
    std::string rarity;
    int age = 0;
    int health = 0;
    int score0 = 0;
    int score1 = 0;
    int score2 = 0;

    if (!(in >> name >> rarity >> age >> health >> score0 >> score1 >> score2)) {
        return in;
    }

    Active_people parsed(name, age, rarity, health, score0, score1, score2);
    p = parsed;
    return in;
}
