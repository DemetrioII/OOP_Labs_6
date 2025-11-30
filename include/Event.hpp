#pragma once

#include <string>



class Event {
	std::string log;
public:
	Event(std::string& description) : log(description) {}
	Event(const char* description="") : log(description) {}

	const std::string& get_description() const {
		return log;
	}
};
