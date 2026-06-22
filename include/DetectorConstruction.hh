#ifndef DetectorConstruction_h
#define DetectorConstruction_h 1

#include "G4VUserDetectorConstruction.hh"
#include "globals.hh"

class G4LogicalVolume;
class G4GenericMessenger;

class DetectorConstruction : public G4VUserDetectorConstruction
{
public:
    DetectorConstruction();
    ~DetectorConstruction() override;

    G4VPhysicalVolume* Construct() override;

    G4double GetWorldZHalfLength() const { return fWorldZHalf; }
    G4double GetFrontSurfaceZ() const { return fFrontSurfaceZ; }
    G4double GetBackSurfaceZ() const { return fBackSurfaceZ; }

    void SetNumStacks(G4int val);
    G4int GetNumStacks() const { return fNumStacks; }

private:
    void DefineMaterials();
    void DefineCommands();

    G4GenericMessenger* fMessenger = nullptr;

    G4int fNumStacks = 1;

    G4double fWorldZHalf = 0.0;
    G4double fFrontSurfaceZ = 0.0;
    G4double fBackSurfaceZ = 0.0;
};

#endif