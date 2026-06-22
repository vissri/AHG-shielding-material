#include "SteppingAction.hh"
#include "EventAction.hh"
#include "RunAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "G4EventManager.hh"
#include "G4Event.hh"
#include "G4ThreeVector.hh"

#include <cmath>

SteppingAction::SteppingAction(EventAction* eventAction,
                               RunAction* runAction,
                               const DetectorConstruction* detector)
    : fEventAction(eventAction),
      fRunAction(runAction),
      fDetector(detector)
{
}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
    G4Track* track = step->GetTrack();

    // Only count the primary incident proton
    if (track->GetDefinition()->GetParticleName() != "proton") return;
    if (track->GetTrackID() != 1) return;
    if (track->GetParentID() != 0) return;

    auto* postPoint = step->GetPostStepPoint();
    if (!postPoint) return;

    // Detect escape from world
    if (postPoint->GetStepStatus() != fWorldBoundary) return;

    const G4ThreeVector dir = track->GetMomentumDirection();
    const G4double theta = dir.theta() / deg;
    const G4double phi   = dir.phi() / deg;
    const G4double ekin  = track->GetKineticEnergy() / MeV;
    const G4double exitZ = postPoint->GetPosition().z() / mm;

    const G4int eventID = G4EventManager::GetEventManager()->GetConstCurrentEvent()->GetEventID();

    if (dir.z() > 0.0) {
        fRunAction->AddTransmission();
        fRunAction->WriteExitRecord(eventID, ekin, theta, phi, exitZ, "transmitted");
    } else {
        fRunAction->AddBackscatter();
        fRunAction->WriteExitRecord(eventID, ekin, theta, phi, exitZ, "backscattered");
    }

    fEventAction->SetEscaped();

    // Kill after recording, so it is not counted more than once
    track->SetTrackStatus(fStopAndKill);
}