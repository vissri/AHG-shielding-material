#ifndef EventAction_h
#define EventAction_h 1

#include "G4UserEventAction.hh"

class RunAction;
class G4Event;

class EventAction : public G4UserEventAction
{
public:
    explicit EventAction(RunAction* runAction);
    ~EventAction() override = default;

    void BeginOfEventAction(const G4Event*) override;
    void EndOfEventAction(const G4Event*) override;

    void SetEscaped() { fEscaped = true; }

private:
    RunAction* fRunAction = nullptr;
    bool fEscaped = false;
};

#endif