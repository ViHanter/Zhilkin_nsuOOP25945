#pragma once
#include <cstddef>
#include <iostream>
#include <string>

class Monster{
private:
	std::string name;
	float V;
	short rating;
	static constexpr std::size_t scores_count = 3;
	int* scores;

	void normalize() {
		if (name.empty()) {
			name = "Unknown";
		}
		if (V < 0.0f) {
			V = 0.0f;
		} else if (V > 1.0f) {
			V = 1.0f;
		}
		if (rating < 0) {
			rating = 0;
		} else if (rating > 100) {
			rating = 100;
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
	Monster()
		: name("Unknown"), V(0.0f), rating(0), scores(new int[scores_count]{}) {
		std::cout << "Monster default constructor\n";
		normalize();
	}

	Monster(const std::string& name_, float V_, short rating_ = 0)
		: name(name_), V(V_), rating(rating_), scores(new int[scores_count]{}) {
		std::cout << "Monster initialization constructor\nMonster has been spawned in Mir Monsters\n";
		normalize();
	}

	Monster(const Monster& m)
		: name(m.name), V(m.V), rating(m.rating), scores(new int[scores_count]) {
		for (std::size_t i = 0; i < scores_count; ++i) {
			scores[i] = m.scores[i];
		}
		std::cout << "Monster copy constructor\n";
		normalize();
	}

	Monster& operator=(const Monster& m) {
		std::cout << "Monster assignment operator\n";
		if (this != &m) {
			name = m.name;
			V = m.V;
			rating = m.rating;
			for (std::size_t i = 0; i < scores_count; ++i) {
				scores[i] = m.scores[i];
			}
			normalize();
		}
		return *this;
	}

	~Monster() {
		delete[] scores;
	}

	const std::string& getName() const { return name; }
	float getV() const { return V; }
	short getRating() const { return rating; }
	int getScore(std::size_t index) const { return index < scores_count ? scores[index] : 0; }

	void setName(const std::string& value) {
		name = value;
		normalize();
	}

	void setV(float value) {
		V = value;
		normalize();
	}

	void setRating(short value) {
		rating = value;
		normalize();
	}

	void setScore(std::size_t index, int value) {
		if (index < scores_count) {
			scores[index] = value;
			normalize();
		}
	}

	void stats() const {
		std::cout << "Name: " << name << "\nV: " << V << "\nrating: " << rating << "\n";
	}
};
