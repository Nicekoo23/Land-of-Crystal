#include "stdafx.h"
#include "Modifiers.h"

std::map<beh_sign, std::string> enumToString::signMap = {
   {WANDERING, "WANDERING"},
   {SEARCHING, "SEARCHING"},
   {HUNGRY, "HUNGRY"},
   {FULL, "FULL"},
   {HUNTING, "HUNTING"},
   {FLEEING, "FLEEING"},
   {DEAD, "DECEASED"},
   {ENEMY, "ENEMY"},
   {PASSIVE, "PASSIVE"},
   {BEH_END_COUNT, "END_COUNT"}
};