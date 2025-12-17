#include "Factory.h"
#include "Squirrel.h"
#include "Knight.h"
#include "SlaveTrader.h"

NPC* Factory::create(const std::string& type, double x, double y, const std::string& name) {
    if (type == "Squirrel") return new Squirrel(x, y, name);
    if (type == "Knight") return new Knight(x, y, name);
    if (type == "SlaveTrader") return new SlaveTrader(x, y, name);
    return nullptr;
}