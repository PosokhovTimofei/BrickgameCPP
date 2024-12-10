#include <gtest/gtest.h>
#include "../snake_console/model/creature.h"
#include "../snake_console/model/food.h"
#include "../snake_console/model/score.h"
#include "../snake_console/controller/controller.h"
#include "../snake_console/controller/controller.h"
#include <fstream>

using namespace s21;

// Creature Tests
TEST(CreatureTest, Initialization) {
    Creature creature(10, 10);
    EXPECT_EQ(creature.getSize(), 4);
    EXPECT_EQ(creature.getArenaWidth(), 10);
    EXPECT_EQ(creature.getArenaHeight(), 10);
}

TEST(CreatureTest, AdvanceMovement) {
    Creature creature(10, 10);
    creature.advance();
    EXPECT_EQ(creature.getSegments()[0].x, 5);
    EXPECT_EQ(creature.getSegments()[0].y, 5);
}

TEST(CreatureTest, ChangeDirection) {
    Creature creature(10, 10);
    creature.updateDirection(UPWARD);
    creature.advance();
    EXPECT_EQ(creature.getSegments()[0].y, 4);
    EXPECT_EQ(creature.getSegments()[0].x, 5);

    creature.updateDirection(DOWNWARD);
    creature.advance();
    EXPECT_NE(creature.getSegments()[0].y, 5); // Reverse direction should not be allowed
}

TEST(CreatureTest, DetectCollisionWithWalls) {
    Creature creature(10, 10);
    creature.updateDirection(UPWARD);
    for (int i = 0; i < 5; ++i) {
        creature.advance();
    }
    EXPECT_TRUE(creature.detectCollision());
}

TEST(CreatureTest, DetectCollisionWithBody) {
    Creature creature(10, 10);
    creature.updateDirection(LEFTWARD);
    creature.advance();
    creature.updateDirection(DOWNWARD);
    creature.advance();
    creature.updateDirection(RIGHTWARD);
    creature.advance();
    creature.updateDirection(UPWARD);
    creature.advance();
    EXPECT_TRUE(creature.detectCollision());
}

TEST(CreatureTest, DetectFoodConsumption) {
    Creature creature(10, 10);
    Coordinate food{5, 5};
    EXPECT_TRUE(creature.detectFoodConsumption(food));
    Coordinate nonFood{1, 1};
    EXPECT_FALSE(creature.detectFoodConsumption(nonFood));
}

TEST(CreatureTest, ExtendBody) {
    Creature creature(10, 10);
    creature.extendBody();
    EXPECT_EQ(creature.getSize(), 5);
}

// Food Tests
TEST(FoodTest, GenerateFoodNotOnCreature) {
    Creature creature(10, 10);
    Coordinate food = generateFood(10, 10, creature);

    auto it = std::find_if(creature.getSegments().begin(), creature.getSegments().end(),
                           [&food](const Coordinate& segment) {
                               return segment.x == food.x && segment.y == food.y;
                           });
    EXPECT_EQ(it, creature.getSegments().end());
}

// Score Tests
TEST(ScoreTest, SaveAndLoadTopScore) {
    std::string testFile = "test_score.txt";

    saveTopScore(testFile, 100);
    int score = loadTopScore(testFile);
    EXPECT_EQ(score, 100);

    // Clean up
    std::remove(testFile.c_str());
}

// Controller Tests
TEST(ControllerTest, HandleInput) {
    Creature creature(10, 10);
    int topScore = 0;
    bool is_boost_enabled = false;
    int active_speed = 200;

    Controller controller(creature, topScore, is_boost_enabled, active_speed);

    controller.handleInput(KEY_UP);
    EXPECT_EQ(creature.getSegments()[0].x, 5);
    controller.updateGame();
    EXPECT_EQ(active_speed, 200);

    controller.handleInput('w');
    EXPECT_TRUE(is_boost_enabled);
    EXPECT_EQ(active_speed, 100);
}

int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}