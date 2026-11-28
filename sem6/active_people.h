#pragma once
#include <cstddef>
#include <iostream>
#include <string>

class Active_people{
private:
	inline static int next_id = 0;
	int id;
	std::string name;
	std::string rarity;
	int age;
	int health;
	static constexpr std::size_t scores_count = 3;
	int* scores;

	void normalize() {
		if (name.empty()) {
			name = "NoName";
		}
		if (rarity != "common" && rarity != "rare" && rarity != "epic" && rarity != "legendary") {
			rarity = "common";
		}
		if (age < 0) {
			age = 0;
		} else if (age > 150) {
			age = 150;
		}
		if (health < 0) {
			health = 0;
		} else if (health > 100) {
			health = 100;
		}
		for (std::size_t i = 0; i < scores_count; ++i) {
			if (scores[i] < 0) {
				scores[i] = 0;
			} else if (scores[i] > 100) {
				scores[i] = 100;
			}
		}
	}

public:
	Active_people()
		: id(++next_id), name("NoName"), rarity("common"), age(0), health(100), scores(new int[scores_count]{}) {
		std::cout << "Active_people default constructor\n";
		normalize();
	}

	Active_people(const std::string& name_, int age_, const std::string& rarity_ = "common", int health_ = 100)
		: id(++next_id), name(name_), rarity(rarity_), age(age_), health(health_), scores(new int[scores_count]{}) {
		std::cout << "Active_people initialization constructor\n";
		normalize();
	}

	Active_people(const Active_people& p)
		: id(++next_id), name(p.name), rarity(p.rarity), age(p.age), health(p.health), scores(new int[scores_count]) {
		for (std::size_t i = 0; i < scores_count; ++i) {
			scores[i] = p.scores[i];
		}
		std::cout << "Active_people copy constructor\n";
		normalize();
	}

	Active_people& operator=(const Active_people& p) {
		std::cout << "Active_people assignment operator\n";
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
		return *this;
	}

	~Active_people() {
		delete[] scores;
	}

	int getId() const { return id; }
	const std::string& getName() const { return name; }
	const std::string& getRarity() const { return rarity; }
	int getAge() const { return age; }
	int getHealth() const { return health; }
	int getScore(std::size_t index) const { return index < scores_count ? scores[index] : 0; }

	void setName(const std::string& value) {
		name = value;
		normalize();
	}

	void setRarity(const std::string& value) {
		rarity = value;
		normalize();
	}

	void setAge(int value) {
		age = value;
		normalize();
	}

	void setHealth(int value) {
		health = value;
		normalize();
	}

	void setScore(std::size_t index, int value) {
		if (index < scores_count) {
			scores[index] = value;
			normalize();
		}
	}
};
