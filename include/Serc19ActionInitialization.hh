#ifndef Serc19ActionInitialization_h
#define Serc19ActionInitialization_h 1

#include "G4VUserActionInitialization.hh"

// Creates the user action classes. In multi-threaded mode Build() is called
// once per worker thread and BuildForMaster() once for the master thread.
// In sequential mode only Build() is called.

class Serc19ActionInitialization : public G4VUserActionInitialization
{
public:
  Serc19ActionInitialization() = default;
  ~Serc19ActionInitialization() override = default;

  void BuildForMaster() const override;
  void Build() const override;
};

#endif
