#include "NPC.h"
#include <random>
#include <cmath>

NPC::NPC(double x, double y, const std::string& name, int move, int kill)
    : x(x), y(y), name(name), move_dist(move), kill_dist(kill) {}

double NPC::distanceTo(const NPC* other) const {
    return std::hypot(x - other->x, y - other->y);
}

void NPC::move() {
    if (!alive) return;

    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> angle(0, 2 * M_PI);
    std::uniform_real_distribution<double> dist(0, move_dist);

    double a = angle(gen);
    double d = dist(gen);

    x += d * std::cos(a);
    y += d * std::sin(a);

    x = std::max(0.0, std::min(500.0, x));
    y = std::max(0.0, std::min(500.0, y));
}

int NPC::rollDice() const {
    thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> d(1, 6);
    return d(gen);
}