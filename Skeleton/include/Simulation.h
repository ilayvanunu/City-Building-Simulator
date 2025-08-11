#pragma once
#include <string>
#include <vector>
#include "Facility.h"
#include "Plan.h"
#include "Settlement.h"
using std::string;
using std::vector;

class BaseAction;
class SelectionPolicy;

class Simulation {
    public:
        Simulation(const string &configFilePath);
        ~Simulation(); // Destructor
        Simulation(const Simulation &other); // Copy Constructor
        Simulation& operator=(const Simulation &other);// Copy Assignment operator
        Simulation(Simulation &&other); // Move Constructor
        Simulation& operator=(Simulation &&other); // Move Assignment operator
        void start();
        void addPlan(const Settlement &settlement, SelectionPolicy *selectionPolicy);
        void addAction(BaseAction *action);
        bool addSettlement(Settlement *settlement);
        bool addFacility(FacilityType facility);
        bool isSettlementExists(const string &settlementName);
        bool isFacilityExists(const string &facilityName); // Auxiliary method
        bool isPlanExists(const int planID); // Auxiliary method
        const vector<BaseAction*> &getActionsLog() const; // Auxiliary method
        const vector<Plan> &getPlansVector() const; // Auxiliary method
        Settlement &getSettlement(const string &settlementName);
        Plan &getPlan(const int planID);
        void step();
        void close();
        void open();

    private:
        bool isRunning;
        int planCounter; //For assigning unique plan IDs
        vector<BaseAction*> actionsLog;
        vector<Plan> plans;
        vector<Settlement*> settlements;
        vector<FacilityType> facilitiesOptions;
};