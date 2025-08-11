#pragma once
#include <vector>
#include "Facility.h"
#include "Settlement.h"
#include "SelectionPolicy.h"
using std::vector;

enum class PlanStatus {
    AVALIABLE,
    BUSY,
};

// Auxiliary method to convert enum to string
std::string PlanStatusToString(PlanStatus status); 

class Plan {
    public:
        Plan(const int planId, const Settlement &settlement, SelectionPolicy *selectionPolicy, const vector<FacilityType> &facilityOptions);
        Plan(const Plan &other);
        Plan(const Plan &other,const Settlement &settlementName); // Auxiliary method - Another Copy Constructor
        virtual ~Plan();
        Plan& operator=(const Plan& other);
        const int getPlanID() const; // Auxiliary method
        const SelectionPolicy* getSelectionPolicy() const; // Auxiliary method
        const Settlement &getSettlement() const; // Auxiliary method
        const int getlifeQualityScore() const;
        const int getEconomyScore() const;
        const int getEnvironmentScore() const;
        void setSelectionPolicy(SelectionPolicy *selectionPolicy);
        void step();
        void printStatus();
        const vector<Facility*> &getFacilities() const;
        const vector<Facility*> &getUnderConstructions() const; // Auxiliary method
        void addFacility(Facility* facility);
        const string toString() const;
        
        

    private:
        int plan_id;
        const Settlement &settlement;
        SelectionPolicy *selectionPolicy; //What happens if we change this to a reference?
        PlanStatus status;
        vector<Facility*> facilities;
        vector<Facility*> underConstruction;
        const vector<FacilityType> &facilityOptions;
        int life_quality_score, economy_score, environment_score;
};