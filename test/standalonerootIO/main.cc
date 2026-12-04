#include "HepMC3/GenEvent.h"
#include "HepMC3/ReaderRootTree.h"
#include "HepMC3/WriterRootTree.h"
#include <iostream>
int main() {
  {
    HepMC3::WriterRootTree out("consumer.root");
    HepMC3::GenEvent evt;
    evt.set_event_number(42);
    out.write_event(evt);
    out.close();
  }
  HepMC3::ReaderRootTree in("consumer.root");
  HepMC3::GenEvent back;
  in.read_event(back);
  in.close();
  if (back.event_number() != 42) { std::cerr << "wrong event number " << back.event_number() << "\n"; return 1; }
  std::cout << "read back event " << back.event_number() << "\n";
  return 0;
}
