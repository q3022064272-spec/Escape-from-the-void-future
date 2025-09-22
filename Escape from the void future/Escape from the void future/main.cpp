#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <cctype>
#include <functional>
#include <memory>
#include "Puzzle.h"
#include "Location.h"
#include "Item.h"
#include "StringProcessor.h"
#include "Player.h"
#include "GameWorld.h"

int main() {
	GameWorld game;
	game.run();
	return 0;
}