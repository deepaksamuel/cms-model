//
// $Id: Serc19RunAction.cc,v 1.15 2003/11/25 16:50:13 maire Exp $
// GEANT4 tag $Name: geant4-07-01 $
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

//#include "Serc19Analysis.hh"

#include "Serc19RunAction.hh"
//#include "g4root.hh"
#include "g4root_defs.hh"

#include "G4Run.hh"
#include "G4RunManager.hh"
#include "G4Threading.hh"
#include "G4MTRunManager.hh"
#include <sstream>
#include <cstdio>

#include "TFileMerger.h"
#include "TSystem.h"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// Output file name: <base>_run<N>.root, or <base>_run<N>_t<thread>.root for
// the per-thread files written by MT workers
static std::string OutputFileName(const G4String& base, G4int runID, G4int threadID=-1) {
  std::ostringstream name;
  name << base << "_run" << runID*10;
  if (threadID >= 0) name << "_t" << threadID;
  name << ".root";
  return name.str();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

Serc19RunAction::Serc19RunAction() {
  Serc19SimAnalysis *pAnalysis = Serc19SimAnalysis::AnPointer;
  theRunActMessenger = new Serc19RunActionMessenger(this);

  if (pAnalysis) {
    for (int ij=0; ij<10; ij++) {pAnalysis->fNtColId[ij]=-1; }
  }

  SetOutputFile("test");
  SetOutputFile2("g4_test.root");

}
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

Serc19RunAction::~Serc19RunAction() {
  
delete theRunActMessenger; theRunActMessenger=0;
 cout<<"Closing Serc19RunAction"<<endl; 
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void Serc19RunAction::BeginOfRunAction(const G4Run* aRun) {

  G4cout << "### RunID "<< aRun->GetRunID() <<" Nevt " <<aRun->GetNumberOfEvent()<< G4endl;

  // On the MT master there is no analysis object: workers do all the output
  Serc19SimAnalysis *pAnalysis = Serc19SimAnalysis::AnPointer;
  if (!pAnalysis) return;

  G4RunManager::GetRunManager()->SetRandomNumberStore(false);
  //  gRandom->SetSeed(1327512);
  int ij=aRun->GetRunID();

  // Each worker thread writes its own file; the master merges them at the
  // end of the run (see EndOfRunAction)
  std::string output_title = G4Threading::IsWorkerThread()
    ? OutputFileName(r_file_title, ij, G4Threading::G4GetThreadId())
    : OutputFileName(r_file_title, ij);

  pAnalysis->OpenRootfiles(output_title);
  cout <<"output_title = "<<output_title<<endl;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void Serc19RunAction::EndOfRunAction(const G4Run* aRun) {

  Serc19SimAnalysis *pAnalysis = Serc19SimAnalysis::AnPointer;
  if (pAnalysis) {
    // Worker thread (or sequential mode): close this thread's file
    pAnalysis->CloseRootfiles();
  } else if (G4Threading::IsMultithreadedApplication()) {
    // MT master: called after all workers have closed their files
    MergeThreadFiles(aRun->GetRunID());
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void Serc19RunAction::MergeThreadFiles(G4int runID) {

  std::string merged = OutputFileName(r_file_title, runID);

  TFileMerger merger(false);
  merger.SetPrintLevel(0);
  if (!merger.OutputFile(merged.c_str(), "RECREATE")) {
    G4cerr << "Cannot create merged file " << merged
           << "; per-thread files are kept" << G4endl;
    return;
  }

  std::vector<std::string> inputs;
  G4int nThreads = G4MTRunManager::GetMasterRunManager()->GetNumberOfThreads();
  for (G4int it=0; it<nThreads; it++) {
    std::string in = OutputFileName(r_file_title, runID, it);
    // AccessPathName returns true if the file does NOT exist
    if (gSystem->AccessPathName(in.c_str())) continue;
    merger.AddFile(in.c_str(), false);
    inputs.push_back(in);
  }

  if (inputs.empty()) {
    G4cerr << "No per-thread files found to merge into " << merged << G4endl;
    return;
  }

  if (merger.Merge()) {
    for (const auto& in : inputs) std::remove(in.c_str());
    G4cout << "Merged " << inputs.size() << " thread files into " << merged << G4endl;
  } else {
    G4cerr << "Merging into " << merged << " failed; per-thread files are kept" << G4endl;
  }
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
