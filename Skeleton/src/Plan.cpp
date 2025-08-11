#include "Plan.h"
#include <iostream>

using namespace std;

// Constructor
Plan::Plan(const int planId, const Settlement &settlement, SelectionPolicy *selectionPolicy, const vector<FacilityType> &facilityOptions)
: plan_id(planId), 
settlement(settlement),
selectionPolicy(selectionPolicy),
status(PlanStatus::AVALIABLE),
facilities(),
underConstruction(),
facilityOptions(facilityOptions),
life_quality_score(0), economy_score(0), environment_score(0){}

// Rule of 3

// Copy Constructor
Plan::Plan(const Plan &other)
: plan_id(other.plan_id),
settlement(other.settlement),
selectionPolicy(other.selectionPolicy->clone()), // Because selectionPolicy is by pointer we use the clone method of its class
status(other.status),
facilities(),
underConstruction(),
facilityOptions(other.facilityOptions),
life_quality_score(other.life_quality_score),
economy_score(other.economy_score),
environment_score(other.environment_score){

    // Because the Facilities inside the vectors are by pointer we are doing deep copy  
    for(Facility* facility : other.facilities)
        facilities.push_back(new Facility(*facility));
        
    for(Facility* facility : other.underConstruction)
        underConstruction.push_back(new Facility(*facility));
}

// Auxiliary method - Another Copy Constructor
Plan::Plan(const Plan &other,const Settlement &settlementName)
: plan_id(other.plan_id),
settlement(settlementName),
selectionPolicy(other.selectionPolicy->clone()), // Because selectionPolicy is by pointer we use the clone method of its class
status(other.status),
facilities(),
underConstruction(),
facilityOptions(other.facilityOptions),
life_quality_score(other.life_quality_score),
economy_score(other.economy_score),
environment_score(other.environment_score){

    // Because the Facilities inside the vectors are by pointer we are doing deep copy  
    for(Facility* facility : other.facilities)
        facilities.push_back(new Facility(*facility));

    for(Facility* facility : other.underConstruction)
        underConstruction.push_back(new Facility(*facility));
}

// Destructor
Plan::~Plan(){
    delete selectionPolicy;

    // Deleting the facilities from the heap and clearing the vector
    for(Facility* facility : facilities)
        delete facility;
    facilities.clear();

    // Deleting the facilities from the heap and clearing the vector
    for(Facility* facility : underConstruction)
        delete facility;
    underConstruction.clear();
}

// Copy Assignment Operator
Plan& Plan::operator=(const Plan& other){
    if(&other != this){
        plan_id = other.plan_id;

        // Deleting the old selectionPolicy and clone the one of other
        delete selectionPolicy;
        selectionPolicy = other.selectionPolicy->clone();

        status = other.status;
        life_quality_score = other.life_quality_score;
        economy_score = other.economy_score;
        environment_score = other.environment_score;

        // Deleting the old facilities, clearing the vector and assignmenting those of the other one
        for(Facility* facility : facilities)
            delete facility;
        facilities.clear();
        for(const Facility* facility : other.facilities)
            facilities.push_back(new Facility(*facility));

        // Deleting the old under constructions facilities, clearing the vector and assignmenting those of the other one
        for(Facility* facility : underConstruction)
            delete facility;
        underConstruction.clear();
        for(const Facility* facility : other.underConstruction)
            underConstruction.push_back(new Facility(*facility));
    }
    return *this;
}

// Auxiliary method
const int Plan::getPlanID() const{
    return plan_id;
}

// Auxiliary method
const SelectionPolicy* Plan::getSelectionPolicy() const{
    return selectionPolicy;
}

// Auxiliary method
const Settlement& Plan::getSettlement() const{
    return  settlement;
} 

const int Plan::getlifeQualityScore() const{
    return life_quality_score;
}

const int Plan::getEconomyScore() const{
    return economy_score;
}

const int Plan::getEnvironmentScore() const{
    return environment_score;
}

// Deleting the current SelectionPolicy and updating the new SelectionPolicy
void Plan::setSelectionPolicy(SelectionPolicy *selectionPolicy){
    delete this->selectionPolicy;
    this->selectionPolicy = selectionPolicy;
}

// According to simulateStep
void Plan::step(){
    // Stage 1
    if(status == PlanStatus::AVALIABLE){
        // Stage 2
        while(underConstruction.size() < settlement.SettlementTypeLimit()){
            const FacilityType &currTypeToBuild = selectionPolicy->selectFacility(facilityOptions);
            Facility* currFacilityToBuild = new Facility(currTypeToBuild, settlement.getName());
            addFacility(currFacilityToBuild);
        }
        // Part of stage 4
    status = PlanStatus::BUSY;
    }
    // Stage 3
    for(size_t i = 0; i < underConstruction.size(); i++){
        // Using Facility's step method to reduce the timeLeft and set the status as needed
        underConstruction[i]->step();
        // If the construction has done
        if(underConstruction[i]->getStatus() == FacilityStatus::OPERATIONAL){
            // Updating the Plan's scores
            life_quality_score += underConstruction[i]->getLifeQualityScore();
            economy_score += underConstruction[i]->getEconomyScore();
            environment_score += underConstruction[i]->getEnvironmentScore();
            // Moving the Facility from underConstruction to facilities vector
            facilities.push_back(underConstruction[i]);
            // Decreasing i by 1 because the vector's size decreased by 1 too
            underConstruction.erase(underConstruction.begin() + i);
            i--;
            // Stage 4
            if(status == PlanStatus::BUSY)
                status = PlanStatus::AVALIABLE;
        }
    }
}

// Auxiliary method to convert enum to string
std::string PlanStatusToString(PlanStatus status){
    switch (status) {
     case PlanStatus::AVALIABLE: return "AVALIABLE";
     case PlanStatus::BUSY: return "BUSY";
     default: return "UNKNOWN";
    }
}

void Plan::printStatus(){
       cout << PlanStatusToString(status) << endl;
}

const vector<Facility*> &Plan::getFacilities() const{
    return facilities;
}

// Auxiliary method
const vector<Facility*>& Plan::getUnderConstructions() const{
    return underConstruction;
}

// Adding the right Facility by method selectFacility of the Plan's selectionPolicy to underConstruction
void Plan::addFacility(Facility* facility){
    underConstruction.push_back(facility);
}

const string Plan::toString() const{
    string toString = "PlanID: " + to_string(plan_id) + "\n"
                    + "SettlementName: " + settlement.getName() + "\n"
                    + "PlanStatus: " + PlanStatusToString(status) +"\n"
                    + "SelectionPolicy: " + selectionPolicy->toString() +"\n"
                    + "LifeQualityScore: " + to_string(life_quality_score) + "\n"
                    + "EconomyScore: " + to_string(economy_score) + "\n"
                    + "EnvironmentScore: " + to_string(environment_score) + "\n";

        for (const Facility* facility : facilities) {
            toString += "facilityName: " + facility->getName() + "\n"
                      + "facilityStatus: " + FacilityStatusToString(facility->getStatus()) + "\n";
        }

        for (const Facility* facility : underConstruction) {
            toString += "facilityName: " + facility->getName() + "\n"
                      + "facilityStatus: " + FacilityStatusToString(facility->getStatus()) + "\n";
        }

    return toString;
}

