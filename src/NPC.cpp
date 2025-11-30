#include "../include/Knight.hpp"
#include "../include/Dragon.hpp"
#include "../include/Elf.hpp"

NPC* NPC::deserialize(std::istream& is) {
	std::string type, name;
	is >> type >> name;

	if (type == "Knight") return new Knight(name);
	if (type == "Dragon") return new Dragon(name);
	if (type == "Elf")    return new Elf(name);

	return nullptr;

	throw std::runtime_error("Unknown NPC type");
}
