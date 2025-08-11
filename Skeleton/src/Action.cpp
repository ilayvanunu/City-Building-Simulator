#include "Action.h"
#include <iostream>

using namespace std;

extern Simulation *backup;

// Auxiliary method to convert enum to string
string ActionStatusToString(ActionStatus status){
    switch (status) {
     case ActionStatus::COMPLETED: return " COMPLETED";
     case ActionStatus::ERROR: return " ERROR";
     default: return "UNKNOWN";
    }
}

// ------------------------------------- BaseAction ---------------------------------------------

// Constructor
BaseAction::BaseAction(): errorMsg(""),status(ActionStatus::COMPLETED){}

ActionStatus BaseAction::getStatus() const{
    return status;
}

// Change status to COMPLETE
void BaseAction::complete(){
    status = ActionStatus::COMPLETED;
}

// Change status to ERROR and sets the errorMsg
void BaseAction::error(string errorMsg){
    this->errorMsg = errorMsg;
    status = ActionStatus::ERROR;
}

const string& BaseAction::getErrorMsg() const{
    return errorMsg;
}

// ------------------------------------- SimulateStep ---------------------------------------------

// Constructor
SimulateStep::SimulateStep(const int numOfSteps)
: numOfSteps(numOfSteps){}

// Simulates 'numOfSteps' steps through Simulation class and add the action to actionsLog vector
void SimulateStep::act(Simulation &simulation){
    for(int i = 1; i <= numOfSteps; i++)
        simulation.step();
    complete();
    simulation.addAction(this);
}

const string SimulateStep::toString() const{
    string toString = "step " + to_string(numOfSteps) + ActionStatusToString(getStatus());
    return toString;
}

// clone method we wrote in the lecture
SimulateStep* SimulateStep::clone() const{
    return new SimulateStep(*this);
}

// -------------------------------------- AddPlan ------------------------------------------------

// Constructor
AddPlan::AddPlan(const string &settlementName, const string &selectionPolicy)
: settlementName(settlementName), selectionPolicy(selectionPolicy){}

// Auxiliary method that gets an abbreviation string of SelectionPolicy and outputs a pointer to a new SelectionPolicy (if exist) 
SelectionPolicy* AddPlan::stringToPolicy(const string SelectionPolicy){
    if(SelectionPolicy == "nve")
        return new NaiveSelection();
    else if(SelectionPolicy == "bal")
        return new BalancedSelection(0,0,0);
    else if(SelectionPolicy == "eco")
        return new EconomySelection();
    else if (SelectionPolicy == "env")
        return new SustainabilitySelection();
    else 
        return nullptr;
}

// Checks if the input is ok, add the plan through Simulation class method and then add the action to actionsLog vector
void AddPlan::act(Simulation &simulation){
    // If the settlement exists
    if(!simulation.isSettlementExists(settlementName)){
        error("Error: Cannot create this plan");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }
    Settlement &settlementToAdd = simulation.getSettlement(settlementName);
    SelectionPolicy *selectionPolicyToAdd = stringToPolicy(selectionPolicy);
    // If the selectionPolicy is real one
    if(!selectionPolicyToAdd){
        error("Error: Cannot create this plan");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }
    simulation.addPlan(settlementToAdd,selectionPolicyToAdd);
    complete();
    simulation.addAction(this);
}

const string AddPlan::toString() const{
    string toString = "plan " + settlementName + " " + selectionPolicy + ActionStatusToString(getStatus());
    return toString;
}

// clone method we wrote in the lecture
AddPlan* AddPlan::clone() const {
    return new AddPlan(*this);
}

// ------------------------------------ AddSettlement ---------------------------------------------

// Constructor
AddSettlement::AddSettlement(const string &settlementName,SettlementType settlementType)
: settlementName(settlementName), settlementType(settlementType){}

// Build it and add it if nessecery to actionsLog
void AddSettlement::act(Simulation &simulation){
    // Checks if the input already exists in the simulation
    if(simulation.isSettlementExists(settlementName)){
        error("Error: Settlement already exists");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }
    Settlement *settlementToAdd = new Settlement(settlementName,settlementType);
    simulation.addSettlement(settlementToAdd);
    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
AddSettlement* AddSettlement::clone() const{
    return new AddSettlement(*this);
}

const string AddSettlement::toString() const{
    string toString = "settlement " + settlementName + " " + to_string(settlementTypeToInt(settlementType)) + ActionStatusToString(getStatus());
    return toString;
}

// ---------------------------------------- AddFacility -------------------------------------------

// Constructor
AddFacility::AddFacility(const string &facilityName, const FacilityCategory facilityCategory, const int price, const int lifeQualityScore, const int economyScore, const int environmentScore)
: facilityName(facilityName), 
facilityCategory(facilityCategory),
price(price),
lifeQualityScore(lifeQualityScore),
economyScore(economyScore),
environmentScore(environmentScore){}

// Build it and add it if nessecery to actionsLog vector
void AddFacility::act(Simulation &simulation){
    // Checks if the input already exists in the simulation
    if(simulation.isFacilityExists(facilityName)){
        error("Error: Facility already exists");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }
    FacilityType facilityToAdd = FacilityType(facilityName,facilityCategory,price,lifeQualityScore,economyScore,environmentScore);
    simulation.addFacility(facilityToAdd);
    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
AddFacility* AddFacility::clone() const{
    return new AddFacility(*this);
}

const string AddFacility::toString() const{
    string toString = "facility " + facilityName + " "
                    + FacilityCategoryToString(facilityCategory) + " "
                    + to_string(price) + " "
                    + to_string(lifeQualityScore) + " "
                    + to_string(economyScore) + " "
                    + to_string(environmentScore)
                    + ActionStatusToString(getStatus());
    return toString;
}

// ---------------------------------------- PrintPlanStatus ----------------------------------------

// Constructor
PrintPlanStatus::PrintPlanStatus(int planId) : planId(planId){}

// Printing the Plan's Status using Plan's class toString method only if the plan exists and add it to actionsLog vector
void PrintPlanStatus::act(Simulation &simulation){
    // Checks if the plan isn't already exists in the simulation
    if(!simulation.isPlanExists(planId)){
        error("Error: Plan doesn't exists");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }
    cout << simulation.getPlan(planId).toString() << endl;
    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
PrintPlanStatus* PrintPlanStatus::clone() const{
    return new PrintPlanStatus(*this);
}

const string PrintPlanStatus::toString() const{
    string toString = "planStatus " + to_string(planId) + ActionStatusToString(getStatus());
    return toString;
}

// ---------------------------------------- ChangePlanPolicy ----------------------------------------

// Constructor
ChangePlanPolicy::ChangePlanPolicy(const int planId, const string &newPolicy)
: planId(planId), newPolicy(newPolicy){}

// Auxiliary method - Making the new SelectionPolicy
SelectionPolicy* ChangePlanPolicy::makePolicyToSet(Simulation &simulation){

    if(newPolicy == "bal"){

        // Getting the Plan's scores (of the facilities vector)
        int currLifeQualityScore = simulation.getPlan(planId).getlifeQualityScore();
        int currEconomyScore = simulation.getPlan(planId).getEconomyScore();
        int currEnvironmentScore = simulation.getPlan(planId).getEnvironmentScore();

        // Getting the Plan's scores (of the underConstructions vector)
        for(Facility *facility : simulation.getPlan(planId).getUnderConstructions()){
            currLifeQualityScore += facility->getLifeQualityScore();
            currEconomyScore += facility->getEconomyScore();
            currEnvironmentScore += facility->getEnvironmentScore();
        }

        return new BalancedSelection(currLifeQualityScore,currEconomyScore,currEnvironmentScore);
    }
    
    else if(newPolicy == "nve")
        return new NaiveSelection();

    else if(newPolicy == "eco")
        return new EconomySelection();

    else
        return new SustainabilitySelection();
}

// Changing the Plan's SelectionPolicy only if the plan exists and if new policy is different then the current
void ChangePlanPolicy::act(Simulation &simulation){
    // Checks if the plan isn't already exists in the simulation
    if(!simulation.isPlanExists(planId)){
        error("Error: Cannot change selection policy");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }

    // Checks if it is the same as the previous one
    string currSelectionPolicy = simulation.getPlan(planId).getSelectionPolicy()->toString();
    if(currSelectionPolicy == newPolicy){
        error("Error: Cannot change selection policy");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }

    // Using the auxiliary method
    simulation.getPlan(planId).setSelectionPolicy(makePolicyToSet(simulation));
    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
ChangePlanPolicy* ChangePlanPolicy::clone() const{
    return new ChangePlanPolicy(*this);
}

const string ChangePlanPolicy::toString() const{
    string toString = "changePolicy " + to_string(planId) + " "
                    + newPolicy + ActionStatusToString(getStatus());
    return toString;
    }

// ---------------------------------------- PrintActionsLog ----------------------------------------

// Constructor
PrintActionsLog::PrintActionsLog(){}

void PrintActionsLog::act(Simulation &simulation){
    for(BaseAction* action : simulation.getActionsLog())
        cout << action->toString() << endl;
    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
PrintActionsLog* PrintActionsLog::clone() const{
    return new PrintActionsLog(*this);
}

const string PrintActionsLog::toString() const{
    string toString = "log";
    return toString;
}

// --------------------------------------------- Close ---------------------------------------------

// Constructor
Close::Close(){}

// Prints the simulation plans, adding to actionLog vector and calling to close method of the simulation to end it
void Close::act(Simulation &simulation){
    for(Plan plan : simulation.getPlansVector()){
        string currPlan = "planID: " + to_string(plan.getPlanID()) + "\n"
                        + "settlementName: " + plan.getSettlement().getName() + "\n"
                        + "LifeQuality_Score: " + to_string(plan.getlifeQualityScore()) + "\n"
                        + "Economy_Score: " + to_string(plan.getEconomyScore()) + "\n"
                        + " Environment_Score: " + to_string(plan.getEnvironmentScore());

        cout << currPlan << endl;
    }

    complete();
    simulation.addAction(this);

    simulation.close();
}

// clone method we wrote in the lecture
Close* Close::clone() const{
    return new Close(*this);
}

const string Close::toString() const{
    string toString = "close";
    return toString;
}

// --------------------------------------- BackupSimulation ----------------------------------------

// Constructor
BackupSimulation::BackupSimulation(){}

// Deleting the old backup and creating a new one
void BackupSimulation::act(Simulation &simulation){
    // Deleting the old backup
    delete backup;
    // Using copy constructor
    backup = new Simulation(simulation);

    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
BackupSimulation* BackupSimulation::clone() const{
    return new BackupSimulation(*this);
}

const string BackupSimulation::toString() const{
    string toString = "backup" + ActionStatusToString(getStatus());
    return toString;
}

// --------------------------------------- RestoreSimulation ----------------------------------------

// Constructor
RestoreSimulation::RestoreSimulation(){}

void RestoreSimulation::act(Simulation &simulation){
    // If backup isn't already exists
    if(!backup){
        error("Error: No backup available");
        cout << getErrorMsg() << endl;
        simulation.addAction(this);
        return;
    }

    // Using copy assignment operator
    simulation = *backup;
    complete();
    simulation.addAction(this);
}

// clone method we wrote in the lecture
RestoreSimulation* RestoreSimulation::clone() const{
    return new RestoreSimulation(*this);
}

const string RestoreSimulation::toString() const{
    string toString = "restore";
    return toString;
}