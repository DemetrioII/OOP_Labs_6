#include "../include/Board.hpp"


const std::vector<std::pair<int, int>> steps = {{-1, -1}, {-1, 0}, {-1, 1},
													{0, -1},		   {0, 1},
													{1, -1}, {1, 0}, {1, 1}};

Board::Board(int length, int width) : _width(width), _length(length) {
	board.assign(length, std::vector<NPC*>(width));
}

void Board::set_on_board(NPC* npc, int x, int y) {
	board[x][y] = npc;
}

int Board::get_length() const {
	return _length;
}

int Board::get_width() const {
	return _width;
}

NPC* Board::get(int x, int y) {
	return board[x][y];
}

std::vector<NPC*> Board::get_neighbours(int x, int y, int attack_radius) const {
	std::vector<NPC*> neighbours;
	for (int dx = -attack_radius; dx <= attack_radius; ++dx) {
		for (int dy = -attack_radius; dy <= attack_radius; ++dy) {
			if (0 <= x + dx && x + dx < _length &&
					0 <= y + dy && y + dy < _width &&
					board[x + dx][y + dy] != nullptr && !(dx == 0 && dy == 0)) {
				neighbours.push_back(board[x + dx][y + dy]);
			}
		}
	}
	return neighbours;
}

std::vector<NPC*> Board::get_neighbours(NPC* npc, int attack_radius) const {
	std::vector<NPC*> neighbours;
	for (int x = 0; x < _length; ++x) {
		for (int y = 0; y < _width; ++y) {
			if (board[x][y] == npc) {
				for (int dx = -attack_radius; dx <= attack_radius; ++dx) {
					for (int dy = -attack_radius; dy <= attack_radius; ++dy) {
						if (0 <= x + dx && x + dx < _length &&
								0 <= y + dy && y + dy < _width &&
								board[x + dx][y + dy] != nullptr && !(dx == 0 && dy == 0)) {
							neighbours.push_back(board[x + dx][y + dy]);
						}
					}

				}
			}
		}
	}
	return neighbours;
}

std::vector<NPC*> Board::getAllNPCs() const {
	std::vector<NPC*> npcs;
	for (int x = 0; x < _length; ++x) {
		for (int y = 0; y < _width; ++y) {
			if (board[x][y] != nullptr)
				npcs.push_back(board[x][y]);
		}
	}
	return npcs;
}


void Board::serialize(std::ostream& os) const {
    os << _length << " " << _width << "\n";

    auto npcs = getAllNPCs();
    os << npcs.size() << "\n";

    for (NPC* npc : npcs) {
        npc->serialize(os);

        // find coordinates
        int x = -1, y = -1;
        for (int i = 0; i < _length; ++i)
            for (int j = 0; j < _width; ++j)
                if (board[i][j] == npc) { x=i; y=j; }

        os << x << " " << y << "\n";
    }
}

Board Board::deserialize(std::istream& is) {
    int length, width;
    is >> length >> width;

    Board b(length, width);

    int npcCount;
    is >> npcCount;

    for (int k = 0; k < npcCount; ++k) {
        // читаем NPC
        NPC* npc = NPC::deserialize(is);

        int x, y;
        is >> x >> y;

        b.set_on_board(npc, x, y);
    }

    return b;
}

void Board::remove_from_board(int x, int y) {
	delete board[x][y];
	board[x][y] = nullptr;
}
