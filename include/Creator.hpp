#include "NPC.hpp"
#include "Board.hpp"
#include "Knight.hpp"
#include "Dragon.hpp"
#include "Elf.hpp"
#include <memory>

class Creator {
public:
	virtual std::unique_ptr<NPC> createNPC() = 0;

	virtual ~Creator() = default;
};

class KnightCreator : public Creator {
public:
	std::unique_ptr<NPC> createNPC() override {
		auto npc = std::make_unique<Knight>();
		return npc;
	}
};

class DragonCreator : public Creator {
public:
	std::unique_ptr<NPC> createNPC() override {
		auto npc = std::make_unique<Dragon>();
		return npc;
	}
};

class ElfCreator : public Creator {
public:
	std::unique_ptr<NPC> createNPC() override {
		auto npc = std::make_unique<Elf>();
		return npc;
	}
};

