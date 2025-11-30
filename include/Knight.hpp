#pragma once

#include <iostream>
#include "NPC.hpp"

class Knight : public NPC {
public:
	Knight() = default;

	Knight(const std::string& _name)  {
		NPC::name = _name;
	}

	Event beAttackedBy(Knight& k) override {
		Event null_ev;
		return null_ev;
	}

	Event beAttackedBy(Dragon& d) override {
		alive = false;
		Event ev("Рыцарь убит драконом\n");
		return ev;
	}

	Event beAttackedBy(Elf& e) override {
		alive = false;
		Event ev("Рыцарь убит эльфом\n");
		return ev;
	}
	
	Event attack(NPC& other) override {
		return other.beAttackedBy(*this);
	}

	const std::string get_type() const override {
		return "Knight";
	}
};
