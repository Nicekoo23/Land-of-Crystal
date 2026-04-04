#pragma once

// precompiled header

//Core

#define _USE_MATH_DEFINES

#include <queue>
#include <algorithm>
#include <deque>
#include <iostream>
#include <ctime>
#include <cstdlib>
#include <sstream>
#include <fstream>
#include <vector>
#include <map>
#include <string>
#include <memory>
#include <iomanip>
#include <thread>
#include <utility>
#include <list>
#include <chrono>
#include <stack>
#include <set>
#include <cmath>
#include <stdint.h>
#include <climits>
#include <array>
#include <tuple>
#include <math.h>
#include <variant>

//SFML

#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <SFML/Window.hpp>
#include <SFML/Audio.hpp>
#include <SFML/Network.hpp>

// Game

#include "Clock.h"
#include "Modifiers.h"
#include "Utility.h"

#include "InputManager.h"
#include "ResourceRegistry.h"

#include "RNGComp.h"
#include "MoveComp.h"
#include "TweenComp.h"

#include "GuiLib.h"

#define QUIET_NAN std::numeric_limits<double>::quiet_NaN()
#define V2F_NAN sf::Vector2f(QUIET_NAN, QUIET_NAN)

#define GRID_SIZE 100
#define MAX_GUI_OBJECTS_EACH 50

#define CHUNK_VISIBLE