#pragma once
#include "NPC.h"

class SlaveTrader : public NPC {
public:
    SlaveTrader(double x, double y, const std::string& name);
    std::string getType() const override { return "SlaveTrader"; }
    char getSymbol() const override { return 'T'; }
};