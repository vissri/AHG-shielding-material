#ifndef SteppingAction_h
#define SteppingAction_h 1

#include "G4UserSteppingAction.hh"

class EventAction;
class RunAction;
class DetectorConstruction;
class G4Step;

class SteppingAction : public G4UserSteppingAction
{
public:
    SteppingAction(EventAction* eventAction,
                   RunAction* runAction,
                   const DetectorConstruction* detector);
    ~SteppingAction() override = default;

    void UserSteppingAction(const G4Step* step) override;

private:
    EventAction* fEventAction = nullptr;
    RunAction* fRunAction = nullptr;
    const DetectorConstruction* fDetector = nullptr;
};

#endif