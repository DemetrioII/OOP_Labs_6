#include "NPC.hpp"
#include <vector>

class Board;

class AttackVisitor {
public:
	AttackVisitor() = default;

	std::vector<Event> runBattleRound(const Board& board, int attack_radius = 1);
};
