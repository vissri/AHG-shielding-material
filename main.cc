#include "DetectorConstruction.hh"
#include "PhysicsList.hh"
#include "ActionInitialization.hh"

#include "G4RunManagerFactory.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"

int main(int argc, char** argv)
{
    auto* runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Default);

    runManager->SetUserInitialization(new DetectorConstruction());
    runManager->SetUserInitialization(new PhysicsList());
    runManager->SetUserInitialization(new ActionInitialization());

    G4UImanager* uiManager = G4UImanager::GetUIpointer();

    if (argc == 1) {
        auto* ui = new G4UIExecutive(argc, argv);
        auto* visManager = new G4VisExecutive();
        visManager->Initialize();

        uiManager->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();

        delete visManager;
        delete ui;
    } else {
        G4String command = "/control/execute ";
        G4String fileName = argv[1];
        uiManager->ApplyCommand(command + fileName);
    }

    delete runManager;
    return 0;
}
