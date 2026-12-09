//
//=============================================================================
// SimEnergyDepositSD: Class representing a liquid Ar TPC
// Author: Hans Wenzel (Fermilab)
//=============================================================================

#ifndef LARG4_SERVICES_SIMENERGYDEPOSITSD_H
#define LARG4_SERVICES_SIMENERGYDEPOSITSD_H
#include "Geant4/G4ThreeVector.hh"
#include "Geant4/G4VSensitiveDetector.hh"
#include "lardataobj/Simulation/SimEnergyDeposit.h"

class G4Step;
class G4HCofThisEvent;
//class SimEnergyDepositCollection;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
namespace larg4 {

  class SimEnergyDepositSD : public G4VSensitiveDetector {
  public:
    SimEnergyDepositSD(G4String);
    ~SimEnergyDepositSD();
    void Initialize(G4HCofThisEvent*);
    G4bool ProcessHits(G4Step*, G4TouchableHistory*);
    const sim::SimEnergyDepositCollection& GetHits() const { return hitCollection; }

    // Restrict recorded hits to an axis-aligned box in Geant4 global
    // coordinates (internal units, mm). The filter is inactive unless
    // SetFilterBox() has been called -- see the LArG4DetectorService
    // "simEnergyDepositFilter" FHiCL block, which is the configuration hook.
    void SetFilterBox(const G4ThreeVector& lowerLeftCorner,
                      const G4ThreeVector& upperRightCorner);

  private:
    bool IsInFilterBox(const G4ThreeVector& position) const;

    sim::SimEnergyDepositCollection hitCollection;
    bool fFilterBoxActive_ = false;   // set by SetFilterBox only
    G4ThreeVector fFilterBoxMin_;
    G4ThreeVector fFilterBoxMax_;
  };

  //....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
}

#endif //  LARG4_SERVICES_SIMENERGYDEPOSITSD_H
