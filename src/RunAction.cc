#include "RunAction.hh"

#include "G4Run.hh"
#include "G4SystemOfUnits.hh"

#include <iomanip>

RunAction::RunAction()
{
}

RunAction::~RunAction()
{
    if (fCsv.is_open()) {
        fCsv.close();
    }
}

void RunAction::BeginOfRunAction(const G4Run*)
{
    fTransmitted = 0;
    fBackscattered = 0;
    fAbsorbed = 0;

    fCsv.open("proton_exit_angles.csv");
    fCsv << "eventID,category,kinetic_energy_MeV,theta_deg,phi_deg,exit_z_mm\n";
}

void RunAction::EndOfRunAction(const G4Run* run)
{
    const G4int nEvents = run->GetNumberOfEvent();

    std::ofstream out("summary.txt");
    out << "Total events = " << nEvents << "\n";
    out << "Transmitted = " << fTransmitted << "\n";
    out << "Backscattered = " << fBackscattered << "\n";
    out << "Absorbed_or_not_escaped = " << fAbsorbed << "\n";

    if (nEvents > 0) {
        out << std::setprecision(8);
        out << "Transmission fraction = " << static_cast<double>(fTransmitted) / nEvents << "\n";
        out << "Backscatter fraction = " << static_cast<double>(fBackscattered) / nEvents << "\n";
        out << "Absorbed fraction = " << static_cast<double>(fAbsorbed) / nEvents << "\n";
    }

    out.close();

    if (fCsv.is_open()) {
        fCsv.close();
    }
}

void RunAction::AddTransmission()
{
    ++fTransmitted;
}

void RunAction::AddBackscatter()
{
    ++fBackscattered;
}

void RunAction::AddAbsorbed()
{
    ++fAbsorbed;
}

void RunAction::WriteExitRecord(G4int eventID,
                                G4double kineticEnergyMeV,
                                G4double thetaDeg,
                                G4double phiDeg,
                                G4double exitZmm,
                                const G4String& category)
{
    if (fCsv.is_open()) {
        fCsv << eventID << ","
             << category << ","
             << kineticEnergyMeV << ","
             << thetaDeg << ","
             << phiDeg << ","
             << exitZmm << "\n";
    }
}