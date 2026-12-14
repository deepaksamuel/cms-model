#include "Serc19ActionInitialization.hh"
#include "Serc19PrimaryGeneratorAction.hh"
#include "Serc19RunAction.hh"
#include "Serc19EventAction.hh"
#include "Serc19SteppingAction.hh"
#include "Serc19SimAnalysis.hh"

#include "G4AutoDelete.hh"

// Master thread: only the run action, which does no ROOT I/O here
// (Serc19SimAnalysis::AnPointer is null on the master)
void Serc19ActionInitialization::BuildForMaster() const
{
  SetUserAction(new Serc19RunAction);
}

// Worker threads (or the single thread in sequential mode)
void Serc19ActionInitialization::Build() const
{
  // One analysis object (ROOT file, tree, histograms) per thread.
  // Its constructor sets the thread-local Serc19SimAnalysis::AnPointer.
  Serc19SimAnalysis* panalysis = new Serc19SimAnalysis();
  G4AutoDelete::Register(panalysis);  // deleted when the thread ends

  SetUserAction(new Serc19PrimaryGeneratorAction(panalysis));
  SetUserAction(new Serc19RunAction);

  Serc19EventAction* eventaction = new Serc19EventAction;
  SetUserAction(eventaction);
  SetUserAction(new Serc19SteppingAction(eventaction));
}
