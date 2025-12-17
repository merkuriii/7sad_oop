#include "World.h"
#include "Factory.h"
#include <iostream>
#include <random>
#include <chrono>
#include <mutex>
#include <thread>
#include <shared_mutex>
#include <atomic>
#include <vector>
#include <iomanip>

std::mutex cout_mutex;

void World::addNPC(std::unique_ptr<NPC> npc) {
    std::lock_guard<std::shared_mutex> lock(mutex);
    npcs.push_back(std::move(npc));
}

void World::moveThread() {
    while (running) {
        {
            std::shared_lock<std::shared_mutex> lock(mutex);
            for (auto& npc : npcs) {
                if (npc && npc->isAlive()) {
                    npc->move();
                }
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void World::fightThread() {
    while (running) {
        std::vector<NPC*> to_kill;
        {
            std::shared_lock<std::shared_mutex> lock(mutex);
            for (size_t i = 0; i < npcs.size(); ++i) {
                if (!npcs[i] || !npcs[i]->isAlive()) continue;
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    if (!npcs[j] || !npcs[j]->isAlive()) continue;

                    double dist = npcs[i]->distanceTo(npcs[j].get());
                    int max_kill_dist = std::max(npcs[i]->getKillDist(), npcs[j]->getKillDist());
                    if (dist <= max_kill_dist) {
                        int attack = npcs[i]->rollDice();
                        int defense = npcs[j]->rollDice();
                        if (attack > defense) {
                            to_kill.push_back(npcs[j].get());
                            {
                                std::lock_guard<std::mutex> cout_lock(cout_mutex);
                                std::cout << npcs[i]->getName() << " (" << npcs[i]->getType()
                                          << ") killed " << npcs[j]->getName() << " (" << npcs[j]->getType() << ")\n";
                            }
                        }
                    }
                }
            }
        }

        {
            std::lock_guard<std::shared_mutex> lock(mutex);
            for (auto* victim : to_kill) {
                for (auto& npc : npcs) {
                    if (npc.get() == victim) {
                        npc->kill();
                        break;
                    }
                }
            }
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void World::printThread() {
    while (running || time_left > 0) {
        {
            std::lock_guard<std::mutex> lock(cout_mutex);
            std::cout << "\n=== Time left: " << time_left-- << " s | Alive NPCs: ";

            int alive_count = 0;
            {
                std::shared_lock<std::shared_mutex> lock(mutex);
                for (const auto& npc : npcs) {
                    if (npc && npc->isAlive()) {
                        ++alive_count;
                    }
                }
            }

            std::cout << alive_count << " ===\n";
            std::cout << std::flush;
        }

        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

void World::start() {
    // Генерация 50 NPC
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> pos_dist(0, 500);
    std::vector<std::string> types = {"Squirrel", "Knight", "SlaveTrader"};

    for (int i = 0; i < 50; ++i) {
        std::string type = types[gen() % types.size()];
        std::string name = type.substr(0, 1) + std::to_string(i);
        addNPC(std::unique_ptr<NPC>(Factory::create(type, pos_dist(gen), pos_dist(gen), name)));
    }

    std::thread move_t([this] { moveThread(); });
    std::thread fight_t([this] { fightThread(); });
    std::thread print_t([this] { printThread(); });

    std::this_thread::sleep_for(std::chrono::seconds(31));
    running = false;

    if (move_t.joinable()) move_t.join();
    if (fight_t.joinable()) fight_t.join();
    if (print_t.joinable()) print_t.join();

    {
        std::lock_guard<std::mutex> lock(cout_mutex);
        std::cout << "\n=== Simulation finished ===\n";
        int final_alive = 0;
        {
            std::shared_lock<std::shared_mutex> lock(mutex);
            for (const auto& npc : npcs) {
                if (npc && npc->isAlive()) ++final_alive;
            }
        }
        std::cout << "Final alive NPCs: " << final_alive << "\n";
    }
}