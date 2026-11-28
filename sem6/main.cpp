#include "active_people.h"
#include "monster.h"
#include <iostream>

int main() {
  std::cout << "copy constructor: new object from existing\n";
  Active_people Leha("Lesha", 19, "rare", 90);
  Active_people Vitya(Leha);

  std::cout << "assignment operator: existing object gets new values\n";
  Active_people ivan;
  ivan = Leha;

  std::cout << "original id=" << Leha.getId() << ", copy id=" << Vitya.getId()
            << ", assigned id=" << ivan.getId() << "\n";

  std::cout << "same for Monster\n";
  Monster pipline_punsh{"PipeLine Punch", 0.5f, 10};
  Monster pipline_punsh_IIR{pipline_punsh};
  Monster empty;
  empty = pipline_punsh_IIR;

  pipline_punsh_IIR.stats();

  return 0;
}
