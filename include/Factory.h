#pragma once
#include "NPC.h"
#include <string>

class Factory {
public:
    static NPC* create(const std::string& type, double x, double y, const std::string& name);
};