#pragma once
#include <string>

class NPC {
protected:
    double x, y;
    std::string name;
    bool alive = true;
    int move_dist;
    int kill_dist;

public:
    NPC(double x, double y, const std::string& name, int move, int kill);
    virtual ~NPC() = default;

    virtual std::string getType() const = 0;
    virtual char getSymbol() const = 0;

    void move();
    void kill() { alive = false; }
    bool isAlive() const { return alive; }

    double getX() const { return x; }
    double getY() const { return y; }
    const std::string& getName() const { return name; }
    int getKillDist() const { return kill_dist; }

    double distanceTo(const NPC* other) const;
    int rollDice() const;  // 1–6
};