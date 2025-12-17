#pragma once
#include "NPC.h"
#include <vector>
#include <memory>
#include <shared_mutex>
#include <atomic>
#include <thread>

class World {
private:
    std::vector<std::unique_ptr<NPC>> npcs;
    mutable std::shared_mutex mutex;
    std::atomic<bool> running{true};
    std::atomic<int> time_left{30};

public:
    void addNPC(std::unique_ptr<NPC> npc);

    void moveThread();
    void fightThread();
    void printThread();

    void start();
};