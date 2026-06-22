#ifndef RunAction_h
#define RunAction_h 1

#include "G4UserRunAction.hh"
#include "globals.hh"

#include <fstream>
#include <mutex>

class G4Run;

class RunAction : public G4UserRunAction
{
public:
    RunAction();
    ~RunAction() override;

    void BeginOfRunAction(const G4Run* run) override;
    void EndOfRunAction(const G4Run* run) override;

    void AddTransmission();
    void AddBackscatter();
    void AddAbsorbed();
    void WriteExitRecord(G4int eventID,
                         G4double kineticEnergyMeV,
                         G4double thetaDeg,
                         G4double phiDeg,
                         G4double exitZmm,
                         const G4String& category);

private:
    G4int fTransmitted = 0;
    G4int fBackscattered = 0;
    G4int fAbsorbed = 0;

    std::ofstream fCsv;
    std::mutex fMutex;
};

#endif