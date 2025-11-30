#pragma once

#include "Event.hpp"
#include "LogObserver.hpp"
#include <vector>
#include <memory>

class GameManager {
	std::vector<std::weak_ptr<Observer>> observers;
public:
	void addObserver(std::shared_ptr<Observer> obs) {
		observers.push_back(obs);
	}

	void GetEvent(const Event& e) {
		for (auto i = observers.begin(); i != observers.end(); ) {
			if (auto o = i->lock()) {
				o->onEvent(e);
				++i;
			} else {
				i = observers.erase(i);
			}
		}
	}
};
