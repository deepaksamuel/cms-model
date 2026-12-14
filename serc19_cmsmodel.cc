/*
/usr/local/physics/geant4.10.04.p02/examples/extended/exoticphysics/monopole/monopole.cc
 */
#include "Serc19DetectorConstruction.hh"
#include "Serc19ActionInitialization.hh"
#include "Serc19PhysicsList.hh"
#include "Serc19SimAnalysis.hh"

#include "TROOT.h"

#ifdef G4MULTITHREADED
#include "G4MTRunManager.hh"
#else
#include "G4RunManager.hh"
#endif

#include "G4UImanager.hh"
#include "FTFP_BERT.hh"
#include "G4StepLimiterPhysics.hh"

#include "Randomize.hh"

#include "G4VisExecutive.hh"
#include "G4UIExecutive.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

int main(int argc,char** argv) {
  G4cout <<"argc "<<argc;
  for (int i=0; i<argc; i++) G4cout<<" "<<argv[i];
  G4cout<<G4endl;

  // Each worker thread writes its own ROOT file: ROOT must be told it is
  // being used from several threads before any thread touches it
  ROOT::EnableThreadSafety();

  // Choose the Random engine

  long seeds[2]={12334457,1239075};
  time_t systime = time(NULL);
  seeds[0] = (long) systime;
  seeds[1] = (long) (systime*G4UniformRand());
  
  CLHEP::HepRandom::setTheSeeds(seeds);
  CLHEP::HepRandom::showEngineStatus();

  // G4Random::setTheEngine(new CLHEP::RanecuEngine);
  
  // Interactive mode: the UI session (e.g. Qt) must be created before the
  // run manager
  G4UIExecutive* ui = nullptr;
  if (argc == 1) ui = new G4UIExecutive(argc, argv);

  // Construct the default run manager
  
#ifdef G4MULTITHREADED
  G4MTRunManager * runManager = new G4MTRunManager;
  //runManager->SetNumberOfThreads(G4Threading::G4GetNumberOfCores());
  runManager->SetNumberOfThreads(1);
#else
  G4RunManager * runManager = new G4RunManager;
  runManager->SetNumberOfThreads(1);
  G4RunManager::GetRunManager()->SetRunIDCounter(1);
#endif

  // Set mandatory initialization classes
  Serc19DetectorConstruction* detector = new Serc19DetectorConstruction();
  runManager->SetUserInitialization(detector);
  runManager->SetUserInitialization(new Serc19PhysicsList());
  // G4VModularPhysicsList* physicsList = new FTFP_BERT;
  // physicsList->RegisterPhysics(new G4StepLimiterPhysics());
  // runManager->SetUserInitialization(physicsList);
    
  // Set user action classes (primary generator, run, event, stepping)
  runManager->SetUserInitialization(new Serc19ActionInitialization());
  
  // Initialize G4 kernel
  runManager->Initialize();
  
  // Initialize visualization
  G4VisManager* visManager = new G4VisExecutive;
  // G4VisExecutive can take a verbosity argument - see /vis/verbose guidance.
  // G4VisManager* visManager = new G4VisExecutive("Quiet");
  visManager->Initialize();

  // Get the pointer to the User Interface manager
  G4UImanager* UImanager = G4UImanager::GetUIpointer();

  if (argc!=1)   // batch mode
    {
      G4String command = "/control/execute ";
      G4String fileName = argv[1];
      UImanager->ApplyCommand(command+fileName);
    }
  else
    {  // interactive mode : define UI session
      UImanager->ApplyCommand("/control/execute init_vis.mac");
      // #if (ui->IsGUI())
	    // UImanager->ApplyCommand("/control/execute gui.mac");
      ui->SessionStart();
      delete ui;
    }

  // Job termination
  // Free the store: user actions, physics_list and detector_description are
  // owned and deleted by the run manager, so they should not be deleted
  // in the main() program !

  delete visManager;
  // delete eventaction;
  // delete detector;
  delete runManager;

  return 0;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo.....
