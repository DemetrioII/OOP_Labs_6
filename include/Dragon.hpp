#pragma once

#include "NPC.hpp"
#include <iostream>

class Dragon : public NPC {
public:
	Dragon() = default;
	
	Dragon(const std::string& _name) {
		NPC::name = _name;
	}

	Event beAttackedBy(Knight& k) override {
		alive = false;
		Event ev("Дракон убит рыцарем\n");
		return ev;
	}

	Event beAttackedBy(Dragon& d) override {
		alive = false;
		Event ev("Дракон убит драконом\n");
		return ev;
	}

	Event beAttackedBy(Elf& e) override {
		Event null_ev;
		return null_ev;
	}

	Event attack(NPC& other) override {
		return other.beAttackedBy(*this);
	}
	
	const std::string get_type() const override {
		return "Dragon";
	}
};
