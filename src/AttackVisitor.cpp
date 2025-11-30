#include "../include/AttackVisitior.hpp"
#include "../include/Board.hpp"

std::vector<Event> AttackVisitor::runBattleRound(const Board& board, int attack_radius) {
	std::vector<Event> events;
	for (auto npc : board.getAllNPCs()) {
		auto neighbours = board.get_neighbours(npc, attack_radius);
		for (auto &neighbour : neighbours) {
			events.push_back(npc->attack(*neighbour));
		}
	}
	return events;
}

