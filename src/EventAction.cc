#include "EventAction.hh"
#include "RunAction.hh"
#include "G4Event.hh"

EventAction::EventAction(RunAction* runAction)
    : fRunAction(runAction)
{
}

void EventAction::BeginOfEventAction(const G4Event*)
{
    fEscaped = false;
}

void EventAction::EndOfEventAction(const G4Event*)
{
    if (!fEscaped) {
        fRunAction->AddAbsorbed();
    }
}