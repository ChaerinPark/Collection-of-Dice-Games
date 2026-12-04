//Name: Chaerin Park
//Project: Collection of Dice Games
//Course: C++ Programming
//Fall 2026

#pragma once

#include <string>

namespace Color {
	enum class Code { None, Red, Green, Gray };

	inline std::string Paint(const std::string& text, Code code) {
		switch (code) {
		case Code::Red:   return "\x1b[31m" + text + "\x1b[0m";
		case Code::Green: return "\x1b[32m" + text + "\x1b[0m";
		case Code::Gray:  return "\x1b[90m" + text + "\x1b[0m";
		default:          return text;
		}
	}
}