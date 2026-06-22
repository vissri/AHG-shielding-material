#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4Material.hh"
#include "G4Element.hh"
#include "G4SystemOfUnits.hh"
#include "G4VisAttributes.hh"
#include "G4Colour.hh"
#include "G4GenericMessenger.hh"
#include "G4RunManager.hh"
#include "G4ThreeVector.hh"
#include "G4String.hh"
#include "G4ios.hh"

DetectorConstruction::DetectorConstruction()
{
    DefineCommands();
}

DetectorConstruction::~DetectorConstruction()
{
    delete fMessenger;
}

void DetectorConstruction::DefineCommands()
{
    fMessenger = new G4GenericMessenger(this, "/det/", "Detector control");

    auto& numStacksCmd =
    fMessenger->DeclareMethod("setNumStacks",
                              &DetectorConstruction::SetNumStacks,
                              "Set number of Al/Graphene/PET stacks.");
    numStacksCmd.SetParameterName("nStacks", false);
    numStacksCmd.SetRange("nStacks >= 1");
    numStacksCmd.SetStates(G4State_PreInit);
}

void DetectorConstruction::SetNumStacks(G4int val)
{
    if (val < 1) {
        G4Exception("DetectorConstruction::SetNumStacks",
                    "InvalidSetup",
                    JustWarning,
                    "Number of stacks must be >= 1. Keeping previous value.");
        return;
    }

    fNumStacks = val;
    G4cout << "Detector: number of Al/Graphene/PET stacks set to "
           << fNumStacks << G4endl;
}

void DetectorConstruction::DefineMaterials()
{
    auto* nist = G4NistManager::Instance();

    nist->FindOrBuildMaterial("G4_Al");
    nist->FindOrBuildMaterial("G4_Galactic");

    auto* C = nist->FindOrBuildElement("C");
    auto* H = nist->FindOrBuildElement("H");
    auto* O = nist->FindOrBuildElement("O");

    if (G4Material::GetMaterial("Graphene", false) == nullptr) {
        auto* graphene = new G4Material("Graphene", 2.267 * g/cm3, 1, kStateSolid);
        graphene->AddElement(C, 1);
    }

    if (G4Material::GetMaterial("PET", false) == nullptr) {
        auto* pet = new G4Material("PET", 1.38 * g/cm3, 3, kStateSolid);
        pet->AddElement(C, 10);
        pet->AddElement(H, 8);
        pet->AddElement(O, 4);
    }
}

G4VPhysicalVolume* DetectorConstruction::Construct()
{
    DefineMaterials();

    auto* nist = G4NistManager::Instance();

    G4Material* worldMat    = nist->FindOrBuildMaterial("G4_Galactic");
    G4Material* alMat       = nist->FindOrBuildMaterial("G4_Al");
    G4Material* grapheneMat = G4Material::GetMaterial("Graphene");
    G4Material* petMat      = G4Material::GetMaterial("PET");

    const G4double sizeXY = 4.0 * cm;

    const G4double alT  = 2.0 * nm;
    const G4double grT  = 58.0 * nm;
    const G4double petT = 125.0 * um;

    const G4double oneStackT = alT + grT + petT;
    const G4double totalT = fNumStacks * oneStackT;

    const G4double marginXY = 1.0 * cm;
    const G4double marginZ  = 1.0 * cm;

    const G4double worldX = sizeXY + 2.0 * marginXY;
    const G4double worldY = sizeXY + 2.0 * marginXY;
    const G4double worldZ = totalT + 2.0 * marginZ;

    fWorldZHalf = worldZ / 2.0;

    auto* solidWorld = new G4Box("World", worldX/2., worldY/2., worldZ/2.);
    auto* logicWorld = new G4LogicalVolume(solidWorld, worldMat, "World");
    auto* physWorld = new G4PVPlacement(
        nullptr, G4ThreeVector(), logicWorld, "World", nullptr, false, 0, true);

    const G4double zFront = -totalT / 2.0;
    const G4double zBack  =  totalT / 2.0;

    fFrontSurfaceZ = zFront;
    fBackSurfaceZ  = zBack;

    G4double currentZ = zFront;

    for (G4int i = 0; i < fNumStacks; ++i) {

        // Aluminum
        {
            G4String nameSolid = "AlLayer_" + std::to_string(i);
            G4String nameLogic = "AlLayer_" + std::to_string(i);
            G4String namePhys  = "AlLayer_" + std::to_string(i);

            auto* solidAl = new G4Box(nameSolid, sizeXY/2., sizeXY/2., alT/2.);
            auto* logicAl = new G4LogicalVolume(solidAl, alMat, nameLogic);

            new G4PVPlacement(
                nullptr,
                G4ThreeVector(0, 0, currentZ + alT/2.),
                logicAl,
                namePhys,
                logicWorld,
                false,
                i,
                true
            );

            auto* alVis = new G4VisAttributes(G4Colour(0.75, 0.75, 0.75));
            alVis->SetForceSolid(true);
            logicAl->SetVisAttributes(alVis);

            currentZ += alT;
        }

        // Graphene
        {
            G4String nameSolid = "GrapheneLayer_" + std::to_string(i);
            G4String nameLogic = "GrapheneLayer_" + std::to_string(i);
            G4String namePhys  = "GrapheneLayer_" + std::to_string(i);

            auto* solidGr = new G4Box(nameSolid, sizeXY/2., sizeXY/2., grT/2.);
            auto* logicGr = new G4LogicalVolume(solidGr, grapheneMat, nameLogic);

            new G4PVPlacement(
                nullptr,
                G4ThreeVector(0, 0, currentZ + grT/2.),
                logicGr,
                namePhys,
                logicWorld,
                false,
                i,
                true
            );

            auto* grVis = new G4VisAttributes(G4Colour(0.1, 0.1, 0.1));
            grVis->SetForceSolid(true);
            logicGr->SetVisAttributes(grVis);

            currentZ += grT;
        }

        // PET
        {
            G4String nameSolid = "PETLayer_" + std::to_string(i);
            G4String nameLogic = "PETLayer_" + std::to_string(i);
            G4String namePhys  = "PETLayer_" + std::to_string(i);

            auto* solidPET = new G4Box(nameSolid, sizeXY/2., sizeXY/2., petT/2.);
            auto* logicPET = new G4LogicalVolume(solidPET, petMat, nameLogic);

            new G4PVPlacement(
                nullptr,
                G4ThreeVector(0, 0, currentZ + petT/2.),
                logicPET,
                namePhys,
                logicWorld,
                false,
                i,
                true
            );

            auto* petVis = new G4VisAttributes(G4Colour(0.2, 0.8, 0.9));
            petVis->SetForceSolid(true);
            logicPET->SetVisAttributes(petVis);

            currentZ += petT;
        }
    }

    logicWorld->SetVisAttributes(G4VisAttributes::GetInvisible());

    G4cout << "\n===== Detector geometry summary =====" << G4endl;
    G4cout << "Number of stacks = " << fNumStacks << G4endl;
    G4cout << "One stack thickness = " << oneStackT / um << " um" << G4endl;
    G4cout << "Total stack thickness = " << totalT / um << " um" << G4endl;
    G4cout << "Front surface z = " << fFrontSurfaceZ / mm << " mm" << G4endl;
    G4cout << "Back surface z  = " << fBackSurfaceZ / mm << " mm" << G4endl;
    G4cout << "=====================================\n" << G4endl;

    return physWorld;
}