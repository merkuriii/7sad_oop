#include <gtest/gtest.h>
#include "Factory.h"
#include "Squirrel.h"
#include "Knight.h"
#include "SlaveTrader.h"
#include <memory>
#include <cmath>

TEST(FactoryTest, CreateNPC) {
    auto squirrel = std::unique_ptr<NPC>(Factory::create("Squirrel", 100, 100, "TestS"));
    ASSERT_NE(squirrel, nullptr);
    EXPECT_EQ(squirrel->getType(), "Squirrel");
    EXPECT_EQ(squirrel->getSymbol(), 'S');

    auto knight = std::unique_ptr<NPC>(Factory::create("Knight", 200, 200, "TestK"));
    ASSERT_NE(knight, nullptr);
    EXPECT_EQ(knight->getType(), "Knight");
    EXPECT_EQ(knight->getSymbol(), 'K');

    auto trader = std::unique_ptr<NPC>(Factory::create("SlaveTrader", 300, 300, "TestT"));
    ASSERT_NE(trader, nullptr);
    EXPECT_EQ(trader->getType(), "SlaveTrader");
    EXPECT_EQ(trader->getSymbol(), 'T');

    EXPECT_EQ(Factory::create("Unknown", 0, 0, "Bad"), nullptr);
}


TEST(NPCTest, Move) {
    Squirrel sq(250, 250, "Mover");
    double old_x = sq.getX();
    double old_y = sq.getY();

    sq.move();

    EXPECT_NE(sq.getX(), old_x);
    EXPECT_NE(sq.getY(), old_y);
    EXPECT_GE(sq.getX(), 0.0);
    EXPECT_LE(sq.getX(), 500.0);
    EXPECT_GE(sq.getY(), 0.0);
    EXPECT_LE(sq.getY(), 500.0);

    sq.kill();
    double dead_x = sq.getX();
    double dead_y = sq.getY();
    sq.move();
    EXPECT_EQ(sq.getX(), dead_x);
    EXPECT_EQ(sq.getY(), dead_y);
}

TEST(NPCTest, RollDice) {
    Knight knight(100, 100, "Roller");
    for (int i = 0; i < 100; ++i) {
        int roll = knight.rollDice();
        EXPECT_GE(roll, 1);
        EXPECT_LE(roll, 6);
    }
}

TEST(NPCTest, Distance) {
    SlaveTrader t1(0, 0, "T1");
    SlaveTrader t2(300, 400, "T2");

    EXPECT_NEAR(t1.distanceTo(&t2), 500.0, 1e-6);
    EXPECT_NEAR(t2.distanceTo(&t1), 500.0, 1e-6);
}

TEST(NPCTest, Kill) {
    Squirrel sq(100, 100, "Victim");
    EXPECT_TRUE(sq.isAlive());
    sq.kill();
    EXPECT_FALSE(sq.isAlive());
}

TEST(NPCTest, FightSimulation) {
    Squirrel attacker(100, 100, "Att");
    Knight defender(105, 105, "Def");

    double dist = attacker.distanceTo(&defender);
    EXPECT_LT(dist, 10.0);

    int wins = 0;
    for (int i = 0; i < 1000; ++i) {
        int attack = attacker.rollDice();
        int defense = defender.rollDice();
        if (attack > defense) ++wins;
    }
    EXPECT_GT(wins, 300);
    EXPECT_LT(wins, 600);
}

TEST(NPCTest, DeadDoesNothing) {
    Squirrel dead(200, 200, "Dead");
    dead.kill();

    double x = dead.getX();
    double y = dead.getY();
    dead.move();
    EXPECT_EQ(dead.getX(), x);
    EXPECT_EQ(dead.getY(), y);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}