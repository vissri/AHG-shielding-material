#include "ActionInitialization.hh"

#include "PrimaryGeneratorAction.hh"
#include "RunAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"
#include "DetectorConstruction.hh"

#include "G4RunManager.hh"

void ActionInitialization::Build() const
{
    auto* primary = new PrimaryGeneratorAction();
    SetUserAction(primary);

    auto* runAction = new RunAction();
    SetUserAction(runAction);

    auto* eventAction = new EventAction(runAction);
    SetUserAction(eventAction);

    auto* detector =
        static_cast<const DetectorConstruction*>(G4RunManager::GetRunManager()->GetUserDetectorConstruction());

    SetUserAction(new SteppingAction(eventAction, runAction, detector));
}