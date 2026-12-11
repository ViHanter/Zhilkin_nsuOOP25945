#pragma once

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <string>

template <typename T>
class Entity {
public:
    static constexpr std::size_t scores_count = 3;

private:
    inline static int objects_count = 0;
    inline static int next_id = 0;
    inline static const std::string class_name = "Entity";

    const int id;
    std::string name;
    T power;
    T health;
    T* const scores;

    static void validatePower(T value);
    static void validateHealth(T value);
    static void validateScore(T value);
    void normalize() const;

public:
    Entity();
    Entity(const std::string& name_, T power_, T health_ = T{},
           T score0 = T{}, T score1 = T{}, T score2 = T{});
    Entity(const Entity& other);
    Entity& operator=(const Entity& other);
    ~Entity();

    int getId() const;
    const std::string& getName() const;
    T getPower() const;
    T getHealth() const;
    T getScore(std::size_t index) const;
    static int getObjectsCount();
    static const std::string& getClassName();

    void setName(const std::string& value);
    void setPower(T value);
    void setHealth(T value);
    void setScore(std::size_t index, T value);
};

template <typename T>
void Entity<T>::validatePower(T value) {
    if (value < T{}) {
        throw std::invalid_argument("Entity: power must be non-negative");
    }
}

template <typename T>
void Entity<T>::validateHealth(T value) {
    if (value < T{}) {
        throw std::invalid_argument("Entity: health must be non-negative");
    }
}

template <typename T>
void Entity<T>::validateScore(T value) {
    if (value < T{} || value > static_cast<T>(100)) {
        throw std::invalid_argument("Entity: score must be in [0, 100]");
    }
}

template <typename T>
void Entity<T>::normalize() const {
    if (name.empty()) {
        throw std::invalid_argument("Entity: name must not be empty");
    }
    validatePower(power);
    validateHealth(health);
    for (std::size_t i = 0; i < scores_count; ++i) {
        validateScore(scores[i]);
    }
}

template <typename T>
Entity<T>::Entity()
    : id(++next_id),
      name("Unknown"),
      power(T{}),
      health(T{}),
      scores(new T[scores_count]{}) {
    ++objects_count;
    try {
        normalize();
    } catch (...) {
        --objects_count;
        delete[] scores;
        throw;
    }
    std::cout << "[Entity] default ctor: id=" << id
              << ", count=" << objects_count << '\n';
}

template <typename T>
Entity<T>::Entity(const std::string& name_, T power_, T health_, T score0,
                  T score1, T score2)
    : id(++next_id),
      name(name_),
      power(power_),
      health(health_),
      scores(new T[scores_count]{score0, score1, score2}) {
    ++objects_count;
    try {
        normalize();
    } catch (...) {
        --objects_count;
        delete[] scores;
        throw;
    }
    std::cout << "[Entity] init ctor: id=" << id
              << ", count=" << objects_count << '\n';
}

template <typename T>
Entity<T>::Entity(const Entity& other)
    : id(++next_id),
      name(other.name),
      power(other.power),
      health(other.health),
      scores(new T[scores_count]) {
    ++objects_count;
    try {
        for (std::size_t i = 0; i < scores_count; ++i) {
            scores[i] = other.scores[i];
        }
        normalize();
    } catch (...) {
        --objects_count;
        delete[] scores;
        throw;
    }
    std::cout << "[Entity] copy ctor: id=" << id
              << ", count=" << objects_count << '\n';
}

template <typename T>
Entity<T>& Entity<T>::operator=(const Entity& other) {
    if (this != &other) {
        name = other.name;
        power = other.power;
        health = other.health;
        for (std::size_t i = 0; i < scores_count; ++i) {
            scores[i] = other.scores[i];
        }
        normalize();
    }
    std::cout << "[Entity] operator=: id=" << id
              << ", count=" << objects_count << '\n';
    return *this;
}

template <typename T>
Entity<T>::~Entity() {
    --objects_count;
    std::cout << "[Entity] dtor: id=" << id
              << ", count=" << objects_count << '\n';
    delete[] scores;
}

template <typename T>
const std::string& Entity<T>::getName() const {
    return name;
}

template <typename T>
T Entity<T>::getScore(std::size_t index) const {
    return index < scores_count ? scores[index] : T{};
}

template <typename T>
void Entity<T>::setScore(std::size_t index, T value) {
    if (index >= scores_count) {
        throw std::out_of_range("Entity: score index out of range");
    }
    validateScore(value);
    scores[index] = value;
}

template <typename T>
int Entity<T>::getId() const {
    return id;
}

template <typename T>
T Entity<T>::getPower() const {
    return power;
}

template <typename T>
T Entity<T>::getHealth() const {
    return health;
}

template <typename T>
int Entity<T>::getObjectsCount() {
    return objects_count;
}

template <typename T>
const std::string& Entity<T>::getClassName() {
    return class_name;
}

template <typename T>
void Entity<T>::setName(const std::string& value) {
    if (value.empty()) {
        throw std::invalid_argument("Entity: name must not be empty");
    }
    name = value;
}

template <typename T>
void Entity<T>::setPower(T value) {
    validatePower(value);
    power = value;
}

template <typename T>
void Entity<T>::setHealth(T value) {
    validateHealth(value);
    health = value;
}

template <typename T>
std::ostream& operator<<(std::ostream& out, const Entity<T>& e) {
    out << "[Entity] id=" << e.getId()
        << " class=" << Entity<T>::getClassName()
        << " objects=" << Entity<T>::getObjectsCount()
        << " name=\"" << e.getName() << "\""
        << " power=" << e.getPower()
        << " health=" << e.getHealth()
        << " scores=[" << e.getScore(0) << ", " << e.getScore(1) << ", "
        << e.getScore(2) << "]";
    return out;
}

template <typename T>
std::istream& operator>>(std::istream& in, Entity<T>& e) {
    std::string name;
    T power{};
    T health{};
    T score0{};
    T score1{};
    T score2{};

    if (!(in >> name >> power >> health >> score0 >> score1 >> score2)) {
        return in;
    }

    Entity<T> parsed(name, power, health, score0, score1, score2);
    e = parsed;
    return in;
}
