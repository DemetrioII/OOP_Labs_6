#include "include/Board.hpp"
#include "include/Knight.hpp"
#include "include/Dragon.hpp"
#include "include/Elf.hpp"
#include "include/Creator.hpp"
#include "include/AttackVisitior.hpp"
#include "include/GameManager.hpp"

int main() {
	int n;
	std::cin >> n;
	Board board(500, 500);
	std::vector<std::unique_ptr<NPC>> npcs;
	KnightCreator kc; ElfCreator ec; DragonCreator dc;
	auto co = std::make_shared<ConsoleObserver>();
	auto fo = std::make_shared<FileObserver>();
	GameManager gm;
	gm.addObserver(co);
	gm.addObserver(fo);
	for (int i = 0; i < n; ++i) {
		char c;
		std::cin >> c;
		int x, y;
		std::cin >> x >> y;
		if (c == 'K') {
			npcs.push_back(std::move(kc.createNPC()));
			board.set_on_board(npcs.back().get(), x, y);
		} else if (c == 'E') {
			npcs.push_back(std::move(ec.createNPC()));
			board.set_on_board(npcs.back().get(), x, y);
		} else if (c == 'D') {
			npcs.push_back(std::move(dc.createNPC()));
			board.set_on_board(npcs.back().get(), x, y);
		}
	}

	AttackVisitor attackVisitor;
	int radius;
	std::cin >> radius;
	auto events = attackVisitor.runBattleRound(board, radius);
	for (auto& ev : events) {
		gm.GetEvent(ev);
	}
	return 0;
}

