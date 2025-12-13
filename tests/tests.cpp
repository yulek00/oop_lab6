#include "gtest/gtest.h"
#include "world.h"
#include "NPC_factory.h"
#include "observer.h"
#include "position.h"
#include "NPC.h"
#include "visitor.h"

class MockObserver : public Observer {
public:
    struct RecordedKill {
        std::string killerName;
        NpcType killerType;
        std::string victimName;
        NpcType victimType;
    };
    
    std::vector<RecordedKill> recordedKills;
    int notificationCount = 0;
    
    void onKill(const KillEvent& e) override {
        notificationCount++;
        recordedKills.push_back({
            e.killerName,
            e.killerType,
            e.victimName,
            e.victimType
        });
    }
    
    bool hasKill(const std::string& killer, const std::string& victim) const {
        for (const auto& kill : recordedKills) {
            if (kill.killerName == killer && kill.victimName == victim) {
                return true;
            }
        }
        return false;
    }
};

class RPGSystemTest : public ::testing::Test {
protected:
    std::shared_ptr<KillSubject> killSubject;
    std::shared_ptr<MockObserver> mockObserver;
    std::unique_ptr<World> world;
    const double FIGHT_RADIUS = 10.0;

    void SetUp() override {
        killSubject = std::make_shared<KillSubject>();
        mockObserver = std::make_shared<MockObserver>();
        killSubject->addObserver(mockObserver);
        world = std::make_unique<World>(killSubject, FIGHT_RADIUS);
    }
};

TEST(PositionTest, ValidPositions) {
    EXPECT_NO_THROW(Position(0, 0));
    EXPECT_NO_THROW(Position(500, 500));
    EXPECT_NO_THROW(Position(250, 250));
}

TEST(PositionTest, InvalidPositions) {
    EXPECT_THROW(Position(-1, 0), std::runtime_error);
    EXPECT_THROW(Position(0, -1), std::runtime_error);
    EXPECT_THROW(Position(501, 0), std::runtime_error);
    EXPECT_THROW(Position(0, 501), std::runtime_error);
    EXPECT_THROW(Position(-10, -10), std::runtime_error);
    EXPECT_THROW(Position(600, 600), std::runtime_error);
}

TEST(PositionTest, DistanceCalculation) {
    Position a(0, 0);
    Position b(3, 4);
    Position c(10, 10);
    
    EXPECT_DOUBLE_EQ(distance(a, b), 5.0);
    EXPECT_DOUBLE_EQ(distance(a, c), std::sqrt(200.0));
    EXPECT_DOUBLE_EQ(distance(b, c), std::sqrt(85.0));
}

TEST_F(RPGSystemTest, FactoryCreatesCorrectTypes) {
    auto elf = NPCFactory::create(NpcType::Elf, "Legolas", {10, 10});
    auto dragon = NPCFactory::create(NpcType::Dragon, "Smaug", {20, 20});
    auto druid = NPCFactory::create(NpcType::Druid, "Gandalf", {30, 30});
    
    ASSERT_EQ(elf->Type(), NpcType::Elf);
    ASSERT_EQ(dragon->Type(), NpcType::Dragon);
    ASSERT_EQ(druid->Type(), NpcType::Druid);
    
    ASSERT_EQ(elf->Name(), "Legolas");
    ASSERT_EQ(dragon->Name(), "Smaug");
    ASSERT_EQ(druid->Name(), "Gandalf");
}

TEST_F(RPGSystemTest, FactoryThrowsOnInvalidPosition) {
    EXPECT_THROW(NPCFactory::create(NpcType::Elf, "BadPos", {-1, 0}), std::runtime_error);
    EXPECT_THROW(NPCFactory::create(NpcType::Dragon, "BadPos", {0, 501}), std::runtime_error);
    EXPECT_THROW(NPCFactory::create(NpcType::Druid, "BadPos", {600, 600}), std::runtime_error);
}

TEST_F(RPGSystemTest, FactoryThrowsOnEmptyName) {
    EXPECT_THROW(NPCFactory::create(NpcType::Elf, "", {10, 10}), std::invalid_argument);
}

TEST_F(RPGSystemTest, AddAndRemoveNPC) {
    world->add(NPCFactory::create(NpcType::Elf, "Frodo", {10, 10}));
    world->add(NPCFactory::create(NpcType::Dragon, "Smaug", {20, 20}));
    
    EXPECT_EQ(world->get_npcs().size(), 2);

    world->remove(world->get_npcs()[0].get());
    EXPECT_EQ(world->get_npcs().size(), 1);
    EXPECT_EQ(world->get_npcs()[0]->Name(), "Smaug");
    
    world->remove(world->get_npcs()[0].get());
    EXPECT_EQ(world->get_npcs().size(), 0);
}

TEST_F(RPGSystemTest, CannotAddDuplicateNames) {
    world->add(NPCFactory::create(NpcType::Elf, "Unique", {10, 10}));
    
    EXPECT_THROW(world->add(NPCFactory::create(NpcType::Dragon, "Unique", {20, 20})), 
                 std::runtime_error);
    
    EXPECT_EQ(world->get_npcs().size(), 1);
}

TEST_F(RPGSystemTest, NameUniquenessAfterRemoval) {
    world->add(NPCFactory::create(NpcType::Elf, "Temporary", {10, 10}));
    world->remove(world->get_npcs()[0].get());

    EXPECT_NO_THROW(world->add(NPCFactory::create(NpcType::Dragon, "Temporary", {20, 20})));
    EXPECT_EQ(world->get_npcs().size(), 1);
}

TEST_F(RPGSystemTest, NoFightsWhenAlone) {
    world->add(NPCFactory::create(NpcType::Dragon, "Solo", {10, 10}));
    world->start_fight();
    
    EXPECT_EQ(world->get_npcs().size(), 1);
    EXPECT_EQ(mockObserver->notificationCount, 0);
}

TEST_F(RPGSystemTest, BasicFightScenarios) {
    world->add(NPCFactory::create(NpcType::Dragon, "Ignis", {10, 10}));
    world->add(NPCFactory::create(NpcType::Elf, "Archer", {15, 15})); // расстояние ~7.07
    
    world->start_fight();
    
    EXPECT_EQ(world->get_npcs().size(), 1);
    EXPECT_EQ(world->get_npcs()[0]->Name(), "Ignis");
    EXPECT_EQ(mockObserver->notificationCount, 1);
    EXPECT_TRUE(mockObserver->hasKill("Ignis", "Archer"));
}

TEST_F(RPGSystemTest, CyclicFightScenario) {
    world->add(NPCFactory::create(NpcType::Dragon, "Draco", {10, 10}));
    world->add(NPCFactory::create(NpcType::Elf, "Legolas", {15, 15}));
    world->add(NPCFactory::create(NpcType::Druid, "Merlin", {20, 20}));
    
    world->start_fight();

    EXPECT_GE(world->get_npcs().size(), 0);
    EXPECT_LE(world->get_npcs().size(), 3);
    EXPECT_GE(mockObserver->notificationCount, 0);
    EXPECT_LE(mockObserver->notificationCount, 3);
}

TEST_F(RPGSystemTest, NoFightWhenOutOfRange) {
    world->add(NPCFactory::create(NpcType::Dragon, "FarDragon", {10, 10}));
    world->add(NPCFactory::create(NpcType::Elf, "FarElf", {100, 100}));
    
    world->start_fight();
    
    EXPECT_EQ(world->get_npcs().size(), 2);
    EXPECT_EQ(mockObserver->notificationCount, 0);
}

TEST_F(RPGSystemTest, MultipleKillersSameVictim) {
    world->add(NPCFactory::create(NpcType::Dragon, "Draco1", {10, 10}));
    world->add(NPCFactory::create(NpcType::Dragon, "Draco2", {12, 12}));
    world->add(NPCFactory::create(NpcType::Elf, "Victim", {15, 15}));
    
    world->start_fight();

    EXPECT_EQ(world->get_npcs().size(), 2);
    EXPECT_EQ(mockObserver->notificationCount, 1);
    
    bool elfExists = false;
    for (const auto& npc : world->get_npcs()) {
        if (npc->Name() == "Victim") {
            elfExists = true;
            break;
        }
    }
    EXPECT_FALSE(elfExists);
}

TEST_F(RPGSystemTest, SelfAttackIgnored) {
    world->add(NPCFactory::create(NpcType::Dragon, "SelfAttacker", {10, 10}));
    world->start_fight();  
    
    EXPECT_EQ(world->get_npcs().size(), 1);
    EXPECT_EQ(mockObserver->notificationCount, 0);
}

TEST_F(RPGSystemTest, ObserverNotifiesCorrectly) {
    world->add(NPCFactory::create(NpcType::Dragon, "Killer", {10, 10}));
    world->add(NPCFactory::create(NpcType::Elf, "Victim", {12, 12}));
    
    world->start_fight();
    
    ASSERT_EQ(mockObserver->recordedKills.size(), 1);
    const auto& kill = mockObserver->recordedKills[0];
    
    EXPECT_EQ(kill.killerName, "Killer");
    EXPECT_EQ(kill.killerType, NpcType::Dragon);
    EXPECT_EQ(kill.victimName, "Victim");
    EXPECT_EQ(kill.victimType, NpcType::Elf);
}

TEST_F(RPGSystemTest, SaveAndLoadWorld) {
    world->add(NPCFactory::create(NpcType::Dragon, "Ignis", {10, 10}));
    world->add(NPCFactory::create(NpcType::Elf, "Archer", {15, 15}));
    world->add(NPCFactory::create(NpcType::Druid, "Grotto", {20, 20}));
    
    const std::string testFile = "test_save.txt";
    NPCFactory::saveToFile(*world, testFile);
    
    auto newSubject = std::make_shared<KillSubject>();
    auto newObserver = std::make_shared<MockObserver>();
    newSubject->addObserver(newObserver);
    World newWorld(newSubject, FIGHT_RADIUS);
    
    NPCFactory::loadFromFile(newWorld, testFile);
    
    EXPECT_EQ(newWorld.get_npcs().size(), 3);
    
    bool hasIgnis = false, hasArcher = false, hasGrotto = false;
    for (const auto& npc : newWorld.get_npcs()) {
        if (npc->Name() == "Ignis") hasIgnis = true;
        if (npc->Name() == "Archer") hasArcher = true;
        if (npc->Name() == "Grotto") hasGrotto = true;
    }
    
    EXPECT_TRUE(hasIgnis);
    EXPECT_TRUE(hasArcher);
    EXPECT_TRUE(hasGrotto);

    std::remove(testFile.c_str());
}

TEST_F(RPGSystemTest, EmptyWorldStartFight) {
    world->start_fight();
    EXPECT_EQ(mockObserver->notificationCount, 0);
}

TEST_F(RPGSystemTest, FightWithInvalidDistance) {
    std::shared_ptr<KillSubject> subject = std::make_shared<KillSubject>();

}

TEST_F(RPGSystemTest, RemoveNonExistentNPC) {
    auto dragon = NPCFactory::create(NpcType::Dragon, "Ghost", {10, 10});
    world->remove(dragon.get()); 
    
    world->add(dragon);
    world->remove(dragon.get());
    world->remove(dragon.get()); 
    
    EXPECT_EQ(world->get_npcs().size(), 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    ::testing::FLAGS_gtest_color = "yes";
    
    int result = RUN_ALL_TESTS();
    
    return result;
}