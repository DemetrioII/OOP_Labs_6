#pragma once
#include <string>
#include "GameManager.hpp"

class Knight;
class Dragon;
class Elf;

class NPCTest_Friends;

class NPC {
	friend class NPCTest_Friends;
protected:
	std::string name;

public:
	bool alive = true;

	const std::string& get_name() const {
		return name;
	}

	virtual const std::string get_type() const = 0;

	virtual Event beAttackedBy(Knight& k) = 0;
	virtual Event beAttackedBy(Dragon& d) = 0;
	virtual Event beAttackedBy(Elf& e) = 0;

	virtual Event attack(NPC& other) = 0;
	
	void serialize(std::ostream& os) const {
		os << get_type() << " " << name << " ";
	}

	static NPC* deserialize(std::istream& is);

	virtual ~NPC() = default;
};

