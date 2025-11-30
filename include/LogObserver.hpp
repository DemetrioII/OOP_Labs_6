#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
#include "Event.hpp"

class Observer {
public:
	virtual void onEvent(const Event& e) = 0;
	virtual ~Observer() = default;
};

class FileObserver : public Observer {
	std::ofstream fout;
public:
	FileObserver(std::string filename="log.txt") : fout(filename) {}

	void onEvent(const Event& e) override {
		std::cout << e.get_description() << "\n";
	}
};

class ConsoleObserver : public Observer {
public:
	void onEvent(const Event& e) override {
		std::cout << e.get_description() << "\n";
	}
};
