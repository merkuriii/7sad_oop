#pragma once
#include "NPC.h"

class Knight : public NPC {
public:
    Knight(double x, double y, const std::string& name);
    std::string getType() const override { return "Knight"; }
    char getSymbol() const override { return 'K'; }
};