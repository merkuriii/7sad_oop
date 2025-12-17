#pragma once
#include "NPC.h"

class Squirrel : public NPC {
public:
    Squirrel(double x, double y, const std::string& name);
    std::string getType() const override { return "Squirrel"; }
    char getSymbol() const override { return 'S'; }
};