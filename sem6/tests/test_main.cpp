#include <gtest/gtest.h>
#include "active_people.h"
#include "monster.h"

TEST(ActivePeopleTest, DefaultConstructorKeepsInvariant) {
  Active_people p;
  EXPECT_GT(p.getId(), 0);
  EXPECT_EQ(p.getName(), "NoName");
  EXPECT_EQ(p.getRarity(), "common");
  EXPECT_EQ(p.getAge(), 0);
  EXPECT_EQ(p.getHealth(), 100);
}

TEST(ActivePeopleTest, InitConstructorNormalizesBadValues) {
  Active_people p("", -5, "mythic", 200);
  EXPECT_EQ(p.getName(), "NoName");
  EXPECT_EQ(p.getRarity(), "common");
  EXPECT_EQ(p.getAge(), 0);
  EXPECT_EQ(p.getHealth(), 100);
}

TEST(ActivePeopleTest, CopyConstructorCopiesFieldsAndCreatesNewId) {
  Active_people original("Lesha", 19, "rare", 90);
  Active_people copy(original);
  EXPECT_NE(copy.getId(), original.getId());
  EXPECT_EQ(copy.getName(), "Lesha");
  EXPECT_EQ(copy.getRarity(), "rare");
  EXPECT_EQ(copy.getAge(), 19);
  EXPECT_EQ(copy.getHealth(), 90);
}

TEST(ActivePeopleTest, AssignmentCopiesFieldsButKeepsId) {
  Active_people source("Lesha", 19, "epic", 80);
  Active_people target;
  const int target_id = target.getId();

  target = source;

  EXPECT_EQ(target.getId(), target_id);
  EXPECT_EQ(target.getName(), "Lesha");
  EXPECT_EQ(target.getRarity(), "epic");
  EXPECT_EQ(target.getAge(), 19);
  EXPECT_EQ(target.getHealth(), 80);
}

TEST(ActivePeopleTest, SelfAssignmentKeepsValues) {
  Active_people p("Lesha", 19, "rare", 90);
  p.setScore(0, 42);
  const int id = p.getId();

  p = p;

  EXPECT_EQ(p.getId(), id);
  EXPECT_EQ(p.getName(), "Lesha");
  EXPECT_EQ(p.getAge(), 19);
  EXPECT_EQ(p.getHealth(), 90);
  EXPECT_EQ(p.getScore(0), 42);
}

TEST(ActivePeopleTest, SettersNormalizeInvariant) {
  Active_people p("Lesha", 19);
  p.setName("");
  p.setRarity("mythic");
  p.setAge(200);
  p.setHealth(-10);

  EXPECT_EQ(p.getName(), "NoName");
  EXPECT_EQ(p.getRarity(), "common");
  EXPECT_EQ(p.getAge(), 150);
  EXPECT_EQ(p.getHealth(), 0);
}

TEST(ActivePeopleTest, GettersReturnValidValues) {
  Active_people p("Ivan", 25, "legendary", 75);
  EXPECT_EQ(p.getName(), "Ivan");
  EXPECT_EQ(p.getRarity(), "legendary");
  EXPECT_EQ(p.getAge(), 25);
  EXPECT_EQ(p.getHealth(), 75);

  p.setName("Ivan Petrov");
  p.setRarity("epic");
  p.setAge(30);
  p.setHealth(60);

  EXPECT_EQ(p.getName(), "Ivan Petrov");
  EXPECT_EQ(p.getRarity(), "epic");
  EXPECT_EQ(p.getAge(), 30);
  EXPECT_EQ(p.getHealth(), 60);
}

TEST(MonsterTest, DefaultConstructorKeepsInvariant) {
  Monster m;
  EXPECT_EQ(m.getName(), "Unknown");
  EXPECT_FLOAT_EQ(m.getV(), 0.0f);
  EXPECT_EQ(m.getRating(), 0);
}

TEST(MonsterTest, InitConstructorNormalizesBadValues) {
  Monster m("", 2.5f, -3);
  EXPECT_EQ(m.getName(), "Unknown");
  EXPECT_FLOAT_EQ(m.getV(), 1.0f);
  EXPECT_EQ(m.getRating(), 0);
}

TEST(MonsterTest, CopyConstructorCopiesAllFields) {
  Monster original("PipeLine Punch", 0.5f, 10);
  Monster copy(original);

  EXPECT_EQ(copy.getName(), "PipeLine Punch");
  EXPECT_FLOAT_EQ(copy.getV(), 0.5f);
  EXPECT_EQ(copy.getRating(), 10);
}

TEST(MonsterTest, AssignmentCopiesAllFields) {
  Monster source("PipeLine Punch", 0.75f, 20);
  Monster target;

  target = source;

  EXPECT_EQ(target.getName(), "PipeLine Punch");
  EXPECT_FLOAT_EQ(target.getV(), 0.75f);
  EXPECT_EQ(target.getRating(), 20);
}

TEST(MonsterTest, SelfAssignmentKeepsValues) {
  Monster m("PipeLine Punch", 0.5f, 10);
  m.setScore(0, 42);

  m = m;

  EXPECT_EQ(m.getName(), "PipeLine Punch");
  EXPECT_FLOAT_EQ(m.getV(), 0.5f);
  EXPECT_EQ(m.getRating(), 10);
  EXPECT_EQ(m.getScore(0), 42);
}

TEST(MonsterTest, SettersNormalizeInvariant) {
  Monster m("PipeLine Punch", 0.5f, 10);
  m.setName("");
  m.setV(-1.0f);
  m.setRating(200);

  EXPECT_EQ(m.getName(), "Unknown");
  EXPECT_FLOAT_EQ(m.getV(), 0.0f);
  EXPECT_EQ(m.getRating(), 100);

  m.setV(3.0f);
  EXPECT_FLOAT_EQ(m.getV(), 1.0f);
}

TEST(MonsterTest, GettersReturnValidValues) {
  Monster m("PipeLine Punch", 0.5f, 10);
  EXPECT_EQ(m.getName(), "PipeLine Punch");
  EXPECT_FLOAT_EQ(m.getV(), 0.5f);
  EXPECT_EQ(m.getRating(), 10);

  m.setName("IIR");
  m.setV(0.25f);
  m.setRating(50);

  EXPECT_EQ(m.getName(), "IIR");
  EXPECT_FLOAT_EQ(m.getV(), 0.25f);
  EXPECT_EQ(m.getRating(), 50);
}

TEST(ActivePeopleTest, ArrayInitializedToZeroAndNormalized) {
  Active_people p;
  EXPECT_EQ(p.getScore(0), 0);
  EXPECT_EQ(p.getScore(1), 0);
  EXPECT_EQ(p.getScore(2), 0);

  p.setScore(0, -5);
  p.setScore(1, 200);
  p.setScore(2, 42);
  p.setScore(10, 77);

  EXPECT_EQ(p.getScore(0), 0);
  EXPECT_EQ(p.getScore(1), 100);
  EXPECT_EQ(p.getScore(2), 42);
  EXPECT_EQ(p.getScore(10), 0);
}

TEST(ActivePeopleTest, CopyConstructorDeepCopiesArray) {
  Active_people original("Lesha", 19);
  original.setScore(0, 77);

  Active_people copy(original);
  original.setScore(0, 10);

  EXPECT_EQ(copy.getScore(0), 77);
  EXPECT_EQ(original.getScore(0), 10);
}

TEST(ActivePeopleTest, AssignmentDeepCopiesArray) {
  Active_people source("Lesha", 19);
  source.setScore(1, 88);
  Active_people target;

  target = source;
  source.setScore(1, 5);

  EXPECT_EQ(target.getScore(1), 88);
  EXPECT_EQ(source.getScore(1), 5);
}

TEST(MonsterTest, ArrayInitializedToZeroAndNormalized) {
  Monster m;
  EXPECT_EQ(m.getScore(0), 0);
  EXPECT_EQ(m.getScore(1), 0);
  EXPECT_EQ(m.getScore(2), 0);

  m.setScore(0, -5);
  m.setScore(1, 200);
  m.setScore(2, 42);
  m.setScore(10, 77);

  EXPECT_EQ(m.getScore(0), 0);
  EXPECT_EQ(m.getScore(1), 100);
  EXPECT_EQ(m.getScore(2), 42);
  EXPECT_EQ(m.getScore(10), 0);
}

TEST(MonsterTest, CopyConstructorDeepCopiesArray) {
  Monster original("PipeLine Punch", 0.5f, 10);
  original.setScore(0, 77);

  Monster copy(original);
  original.setScore(0, 10);

  EXPECT_EQ(copy.getScore(0), 77);
  EXPECT_EQ(original.getScore(0), 10);
}

TEST(MonsterTest, AssignmentDeepCopiesArray) {
  Monster source("PipeLine Punch", 0.5f, 10);
  source.setScore(1, 88);
  Monster target;

  target = source;
  source.setScore(1, 5);

  EXPECT_EQ(target.getScore(1), 88);
  EXPECT_EQ(source.getScore(1), 5);
}
