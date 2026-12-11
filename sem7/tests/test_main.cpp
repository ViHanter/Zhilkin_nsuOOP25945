#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>
#include <string>

#include "active_people.h"
#include "entity.h"
#include "monster.h"

TEST(ActivePeopleTest, DefaultConstructorKeepsInvariant) {
  Active_people p;
  EXPECT_GT(p.getId(), 0);
  EXPECT_EQ(p.getName(), "NoName");
  EXPECT_EQ(p.getRarity(), "common");
  EXPECT_EQ(p.getAge(), 0);
  EXPECT_EQ(p.getHealth(), 100);
  EXPECT_EQ(p.getScore(0), 0);
  EXPECT_EQ(p.getScore(1), 0);
  EXPECT_EQ(p.getScore(2), 0);
}

TEST(ActivePeopleTest, InitConstructorKeepsValidValues) {
  Active_people p("Lesha", 19, "rare", 90, 10, 20, 30);
  EXPECT_GT(p.getId(), 0);
  EXPECT_EQ(p.getName(), "Lesha");
  EXPECT_EQ(p.getRarity(), "rare");
  EXPECT_EQ(p.getAge(), 19);
  EXPECT_EQ(p.getHealth(), 90);
  EXPECT_EQ(p.getScore(0), 10);
  EXPECT_EQ(p.getScore(1), 20);
  EXPECT_EQ(p.getScore(2), 30);
}

TEST(ActivePeopleTest, InitConstructorThrowsOnInvalidValues) {
  const int base = Active_people::getObjectsCount();
  EXPECT_THROW(Active_people("", 19), std::invalid_argument);
  EXPECT_THROW(Active_people("Lesha", 19, "mythic"), std::invalid_argument);
  EXPECT_THROW(Active_people("Lesha", -1), std::invalid_argument);
  EXPECT_THROW(Active_people("Lesha", 151), std::invalid_argument);
  EXPECT_THROW(Active_people("Lesha", 19, "common", 101), std::invalid_argument);
  EXPECT_THROW(Active_people("Lesha", 19, "common", 100, 0, 0, 101),
               std::invalid_argument);
  EXPECT_EQ(Active_people::getObjectsCount(), base);
}

TEST(ActivePeopleTest, CopyConstructorCopiesFieldsAndCreatesNewId) {
  Active_people original("Lesha", 19, "rare", 90, 10, 20, 30);
  Active_people copy(original);
  EXPECT_NE(copy.getId(), original.getId());
  EXPECT_EQ(copy.getName(), "Lesha");
  EXPECT_EQ(copy.getRarity(), "rare");
  EXPECT_EQ(copy.getAge(), 19);
  EXPECT_EQ(copy.getHealth(), 90);
  EXPECT_EQ(copy.getScore(0), 10);
  EXPECT_EQ(copy.getScore(1), 20);
  EXPECT_EQ(copy.getScore(2), 30);
}

TEST(ActivePeopleTest, AssignmentCopiesFieldsButKeepsId) {
  Active_people source("Lesha", 19, "epic", 80, 1, 2, 3);
  Active_people target;
  const int target_id = target.getId();

  target = source;

  EXPECT_EQ(target.getId(), target_id);
  EXPECT_EQ(target.getName(), "Lesha");
  EXPECT_EQ(target.getRarity(), "epic");
  EXPECT_EQ(target.getAge(), 19);
  EXPECT_EQ(target.getHealth(), 80);
  EXPECT_EQ(target.getScore(0), 1);
  EXPECT_EQ(target.getScore(1), 2);
  EXPECT_EQ(target.getScore(2), 3);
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

TEST(ActivePeopleTest, SettersAcceptValidValues) {
  Active_people p("Lesha", 19);
  p.setName("Ivan Petrov");
  p.setRarity("legendary");
  p.setAge(30);
  p.setHealth(60);
  p.setScore(0, 5);

  EXPECT_EQ(p.getName(), "Ivan Petrov");
  EXPECT_EQ(p.getRarity(), "legendary");
  EXPECT_EQ(p.getAge(), 30);
  EXPECT_EQ(p.getHealth(), 60);
  EXPECT_EQ(p.getScore(0), 5);
}

TEST(ActivePeopleTest, SettersThrowAndKeepPreviousValues) {
  Active_people p("Lesha", 19, "rare", 90, 10, 20, 30);

  EXPECT_THROW(p.setName(""), std::invalid_argument);
  EXPECT_THROW(p.setRarity("mythic"), std::invalid_argument);
  EXPECT_THROW(p.setAge(-1), std::invalid_argument);
  EXPECT_THROW(p.setAge(151), std::invalid_argument);
  EXPECT_THROW(p.setHealth(101), std::invalid_argument);
  EXPECT_THROW(p.setScore(0, -5), std::invalid_argument);
  EXPECT_THROW(p.setScore(0, 101), std::invalid_argument);
  EXPECT_THROW(p.setScore(10, 1), std::out_of_range);

  EXPECT_EQ(p.getName(), "Lesha");
  EXPECT_EQ(p.getRarity(), "rare");
  EXPECT_EQ(p.getAge(), 19);
  EXPECT_EQ(p.getHealth(), 90);
  EXPECT_EQ(p.getScore(0), 10);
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

TEST(ActivePeopleTest, ObjectCountTracksLifetime) {
  const int base = Active_people::getObjectsCount();
  {
    Active_people a;
    EXPECT_EQ(Active_people::getObjectsCount(), base + 1);
    {
      Active_people b(a);
      EXPECT_EQ(Active_people::getObjectsCount(), base + 2);
    }
    EXPECT_EQ(Active_people::getObjectsCount(), base + 1);
  }
  EXPECT_EQ(Active_people::getObjectsCount(), base);
}

TEST(ActivePeopleTest, ClassNameIsStoredAsString) {
  EXPECT_EQ(Active_people::getClassName(), "Active_people");
}

TEST(ActivePeopleTest, EachObjectHasUniqueId) {
  Active_people a;
  Active_people b;
  Active_people c(a);
  EXPECT_NE(a.getId(), b.getId());
  EXPECT_NE(a.getId(), c.getId());
  EXPECT_NE(b.getId(), c.getId());
}

TEST(ActivePeopleTest, OutputContainsIdClassAndCount) {
  Active_people p("Lesha", 19);
  std::ostringstream out;
  out << p;

  const std::string text = out.str();
  EXPECT_NE(text.find("id=" + std::to_string(p.getId())), std::string::npos);
  EXPECT_NE(text.find("class=Active_people"), std::string::npos);
  EXPECT_NE(text.find("objects=" + std::to_string(
                                     Active_people::getObjectsCount())),
            std::string::npos);
  EXPECT_NE(text.find("name=\"Lesha\""), std::string::npos);
}

TEST(ActivePeopleTest, InputParsesValidObjectAndKeepsId) {
  Active_people p("Old", 10);
  const int id = p.getId();

  std::istringstream in("Lesha rare 19 90 10 20 30");
  in >> p;

  EXPECT_EQ(p.getId(), id);
  EXPECT_EQ(p.getName(), "Lesha");
  EXPECT_EQ(p.getRarity(), "rare");
  EXPECT_EQ(p.getAge(), 19);
  EXPECT_EQ(p.getHealth(), 90);
  EXPECT_EQ(p.getScore(0), 10);
  EXPECT_EQ(p.getScore(1), 20);
  EXPECT_EQ(p.getScore(2), 30);
}

TEST(ActivePeopleTest, InputThrowsOnInvalidDataAndKeepsObject) {
  Active_people p("Old", 10);
  std::istringstream in("Lesha mythic 19 90 10 20 30");

  EXPECT_THROW(in >> p, std::invalid_argument);
  EXPECT_EQ(p.getName(), "Old");
}

TEST(EntityTemplateTest, IntInstantiationWorks) {
  Entity<int> e("Sword", 40, 100, 1, 2, 3);
  EXPECT_GT(e.getId(), 0);
  EXPECT_EQ(e.getName(), "Sword");
  EXPECT_EQ(e.getPower(), 40);
  EXPECT_EQ(e.getHealth(), 100);
  EXPECT_EQ(e.getScore(0), 1);
  EXPECT_EQ(e.getScore(1), 2);
  EXPECT_EQ(e.getScore(2), 3);
  EXPECT_EQ(Entity<int>::getClassName(), "Entity");
}

TEST(EntityTemplateTest, DoubleInstantiationWorks) {
  Entity<double> e("Shield", 12.5, 80.0, 5.0, 6.5, 7.25);
  EXPECT_DOUBLE_EQ(e.getPower(), 12.5);
  EXPECT_DOUBLE_EQ(e.getHealth(), 80.0);
  EXPECT_DOUBLE_EQ(e.getScore(2), 7.25);
}

TEST(EntityTemplateTest, CopyAndAssignmentWork) {
  Entity<int> a("Sword", 40);
  Entity<int> b(a);
  Entity<int> c;
  const int c_id = c.getId();

  c = a;

  EXPECT_NE(b.getId(), a.getId());
  EXPECT_EQ(c.getId(), c_id);
  EXPECT_EQ(b.getPower(), 40);
  EXPECT_EQ(c.getPower(), 40);
}

TEST(EntityTemplateTest, ThrowsOnInvalidData) {
  EXPECT_THROW(Entity<int>("", 1), std::invalid_argument);
  EXPECT_THROW(Entity<int>("Sword", -1), std::invalid_argument);
  EXPECT_THROW(Entity<double>("Sword", 1.0, 1.0, 101.0), std::invalid_argument);
}

TEST(EntityTemplateTest, OutputContainsIdClassAndCount) {
  Entity<int> e("Sword", 40);
  std::ostringstream out;
  out << e;

  const std::string text = out.str();
  EXPECT_NE(text.find("id=" + std::to_string(e.getId())), std::string::npos);
  EXPECT_NE(text.find("class=Entity"), std::string::npos);
  EXPECT_NE(text.find("objects="), std::string::npos);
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
