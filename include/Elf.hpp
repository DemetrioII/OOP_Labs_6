#pragma once

#include "NPC.hpp"
#include <iostream>

class Elf : public NPC {
public:
	Elf() = default;

	Elf(const std::string& _name) {
		NPC::name = _name;
	}

	Event beAttackedBy(Knight& k) override {
		Event null_ev;
		return null_ev;
	}

	Event beAttackedBy(Dragon& d) override {
		alive = false;
		Event ev("Эльф убит драконом\n");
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
		return "Elf";
	}
};
