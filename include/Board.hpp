#pragma once

#include <vector>
#include "NPC.hpp"
#include <memory>

class Board {
	std::vector<std::vector<NPC*>> board;

	int _length;
	int _width;
public:
	Board(int length, int width);
	void set_on_board(NPC* npc, int x, int y);
	NPC* get(int x, int y);
	void remove_from_board(int x, int y);

	std::vector<NPC*> get_neighbours(int x, int y, int attack_radius=1) const;
	std::vector<NPC*> get_neighbours(NPC* npc,int attack_radius=1) const;
	std::vector<NPC*> getAllNPCs() const;

	void serialize(std::ostream& os) const;
	static Board deserialize(std::istream& is);

	int get_length() const;
	int get_width() const;
};
