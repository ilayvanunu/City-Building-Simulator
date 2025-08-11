#include "Simulation.h"
#include "Auxiliary.h"
#include "Action.h"
#include <fstream> // For line input operations

using namespace std;

// Constructor
Simulation::Simulation(const string &configFilePath) 

// Initialize isRunning and planCounter
: isRunning(false), planCounter(0),actionsLog(),plans(),settlements(),facilitiesOptions(){

    // Creating an input file stream object and initialize it with the path of the input
    ifstream configFile(configFilePath);
    string line;

    // While there are lines to read
    while(getline(configFile,line)){

        // If the line starts with '#', skip this line
        if(line[0] == '#')
            continue;

        // Moving the line into a vector that will help to seperates the words of it
        vector<string> arguments = Auxiliary::parseArguments(line);

        // If the line express a settlement
        if(arguments[0] == "settlement"){
            
            string settlement_name = arguments[1];
            string typeByString = arguments[2];
            
            SettlementType settlement_type = stringToSettlementType(typeByString);
            
            addSettlement(new Settlement(settlement_name,settlement_type));
        }

        // If the line express a facility
        else if(arguments[0] == "facility"){

            string facility_name = arguments[1];
            string categoryByString = arguments[2];
            int price = stoi(arguments[3]);
            int lifeq_impact = stoi(arguments[4]);
            int eco_impact = stoi(arguments[5]);
            int env_impact = stoi(arguments[6]);

            FacilityCategory category = stringToFacilityCategory(categoryByString);

            addFacility(FacilityType(facility_name,category,price,lifeq_impact,eco_impact,env_impact));
        }

        // If the line express a plan
        else{

            string settlement_name = arguments[1];
            string policyByString = arguments[2];

            // Initialize the SelectionPolicy by the string as a pointer
            SelectionPolicy *selection_policy = nullptr;

            if(policyByString == "nve")
                selection_policy = new NaiveSelection();
            else if(policyByString == "bal")
                selection_policy = new BalancedSelection(0,0,0);
            else if(policyByString == "eco")
                selection_policy = new EconomySelection();
            else
                selection_policy = new SustainabilitySelection();
            
            addPlan(getSettlement(settlement_name),selection_policy);
        }
    }
}

// Destructor
Simulation::~Simulation(){

    // Deleting the actions from the heap and clearing the vector
    for(BaseAction *action : actionsLog)
        delete action;
    actionsLog.clear();

    // Deleting the settlements from the heap and clearing the vector
    for(Settlement *settlement : settlements)
        delete settlement;
    settlements.clear();
}

// Copy Constructor
Simulation::Simulation(const Simulation &other)
: isRunning(other.isRunning), planCounter(other.planCounter),actionsLog(),plans(),settlements(),facilitiesOptions(){

    // Deep Copying the actionLogs vector of other
    for(BaseAction *action : other.actionsLog)
        actionsLog.push_back(action->clone());

    // Deep Copying the settlements vector of other
    for(Settlement *settlement : other.settlements)
        settlements.push_back(new Settlement(*settlement));

    // Deep Copying the plans vector of other
    for(const Plan &plan : other.plans)
        plans.push_back(Plan(plan,getSettlement(plan.getSettlement().getName())));


    // Deep Copying the facilitiesOptions vector of other
    for(const FacilityType &facility : other.facilitiesOptions)
        facilitiesOptions.push_back(FacilityType(facility));
}

// Copy Assignment operator
Simulation& Simulation::operator=(const Simulation &other){
    
    // If the input isn't me
    if(&other != this){

        isRunning = other.isRunning;

        planCounter = other.planCounter;

        //Deleting the old actionsLog, clearing the vector and clone the one of other
        for(BaseAction *action : actionsLog)
            delete action;
        actionsLog.clear();
        for(BaseAction *action : other.actionsLog)
            actionsLog.push_back(action->clone());

        // Deleting the old settlements, clearing the vector and assignmenting those of the other one
        for(Settlement *settlement : settlements)
            delete settlement;
        settlements.clear();
        for(Settlement *settlement : other.settlements)
            settlements.push_back(new Settlement(*settlement));

        // Clearing the vector and assignmenting those of the other one
        plans.clear();
        for(const Plan &plan : other.plans)
            plans.push_back(Plan(plan,getSettlement(plan.getSettlement().getName())));

        // Clearing the vector and assignmenting those of the other one
        facilitiesOptions.clear();
        for(const FacilityType &facility : other.facilitiesOptions)
            facilitiesOptions.push_back(FacilityType(facility));
    }
    return *this;
}

// Move Constructor 
Simulation::Simulation(Simulation &&other)
: isRunning(other.isRunning),
planCounter(other.planCounter),

// move method - transfer ownerships of the other vector's internal data and changes it to null

actionsLog(move(other.actionsLog)), 
plans(move(other.plans)),
settlements(move(other.settlements)),
facilitiesOptions(move(other.facilitiesOptions)){} // Other goes to destructor

// Move Assignment operator
Simulation& Simulation::operator=(Simulation &&other){

    // If the input isn't me
    if(this != &other){

        // Deleting the actions from the heap
        for(BaseAction *action : actionsLog)
            delete action;

        // Deleting the settlements from the heap
        for(Settlement *settlement : settlements)
            delete settlement;

        // Clearing each vector - deleting the current data
        actionsLog.clear();
        plans.clear();
        settlements.clear();
        facilitiesOptions.clear();

        // Moving the data of other to me
        isRunning = other.isRunning;
        planCounter = other.planCounter;
        // move method - transfer ownerships of the other vector's internal data and changes it to null
        actionsLog = move(other.actionsLog);
        plans = move(other.plans);
        settlements = move(other.settlements);
        facilitiesOptions = move(other.facilitiesOptions);
    }

    return *this;

} // Other goes to destructor

// Through here, the user will activate the program
void Simulation::start(){
    
    // Open the simulation
    open();

    while(isRunning){

        string userCommand; // Will hold the input from the user
        getline(cin, userCommand); // Read the full line of user input

        // Parse the input into words
        vector<string> arguments = Auxiliary::parseArguments(userCommand);

        if(arguments.empty())
            continue;

        if(arguments[0] == "step"){
            
            int number_of_steps = stoi(arguments[1]);

            // Building a new SimulateStep object and activite the action
            SimulateStep* action = new SimulateStep(number_of_steps);
            action->act(*this);
        }

        else if(arguments[0] == "plan"){

            string settlement_name = arguments[1];
            string selection_policy = arguments[2];

            // Building a new AddPlan object and activite the action
            AddPlan* action = new AddPlan(settlement_name, selection_policy);
            action->act(*this);
        }

        else if(arguments[0] == "settlement"){

            string settlement_name = arguments[1];
            SettlementType settlement_type = stringToSettlementType(arguments[2]);

            // Building a new AddSettlement object and activite the action
            AddSettlement* action = new AddSettlement(settlement_name, settlement_type);
            action->act(*this);
        }

        else if(arguments[0] == "facility"){
        
            string facility_name = arguments[1];
            FacilityCategory category =stringToFacilityCategory(arguments[2]);
            int price = stoi(arguments[3]);
            int lifeq_impact = stoi(arguments[4]);
            int eco_impact = stoi(arguments[5]);
            int env_impact = stoi(arguments[6]);

            // Building a new AddFacility object and activite the action
            AddFacility* action = new AddFacility(facility_name, category, price, lifeq_impact, eco_impact, env_impact);
            action->act(*this);
        }

        else if(arguments[0] == "planStatus"){

            int plan_id = stoi(arguments[1]);

            // Building a new PrintPlanStatus object and activite the action
            PrintPlanStatus* action = new PrintPlanStatus(plan_id);
            action->act(*this);
        }

        else if(arguments[0] == "changePolicy"){

            int plan_id = stoi(arguments[1]);
            string selection_policy = arguments[2];

            // Building a new ChangePlanPolicy object and activite the action
            ChangePlanPolicy* action = new ChangePlanPolicy(plan_id, selection_policy);
            action->act(*this);
        }

        else if(arguments[0] == "log"){

            // Building a new PrintActionsLog object and activite the action
            PrintActionsLog* action = new PrintActionsLog();
            action->act(*this);
        }

        else if(arguments[0] == "close"){

            // Building a new Close object and activite the action
            Close* action = new Close();
            action->act(*this);
        }

        else if(arguments[0] == "backup"){

            // Building a new BackupSimulation object and activite the action
            BackupSimulation* action = new BackupSimulation();
            action -> act(*this);            
        }

        else if(arguments[0] == "restore"){

            // Building a new RestoreSimulation object and activite the action
            RestoreSimulation* action = new RestoreSimulation();
            action -> act(*this);
        }

        else{
            cout << "Error: Unknown command" << endl;
        }
    }
}

// Creates a new Plan, add it to the plans vector and increment planCounter 
void Simulation::addPlan(const Settlement &settlement, SelectionPolicy *selectionPolicy){
    Plan planToAdd = Plan(planCounter++,settlement,selectionPolicy,facilitiesOptions);
    plans.push_back(planToAdd);
}

// Adding the input to actionsLog vector
void Simulation::addAction(BaseAction *action){
    actionsLog.push_back(action);
}

// Adding the input to the settlements vector, we already checked that the input doesn't exist
bool Simulation::addSettlement(Settlement *settlement){
    settlements.push_back(settlement);
    return true;
}

// Adding the input to the facilitiesOptions vector, we already checked that the input doesn't exist
bool Simulation::addFacility(FacilityType facility){
    facilitiesOptions.push_back(facility);
    return true;
}

// Checks if the input exists in the settlements vector
bool Simulation::isSettlementExists(const string &settlementName){
    for(Settlement *settlement : settlements){
        if(settlement->getName() == settlementName)
            return true;
    }
    return false;
}

// Auxiliary method - Checks if the input exists in the facilitiesOptions vector
bool Simulation::isFacilityExists(const string &facilityName){
    for(FacilityType facility : facilitiesOptions){
        if(facility.getName() == facilityName)
            return true;
    }
    return false;
}

// Auxiliary method - Checks if the input exists in the plans vector
bool Simulation::isPlanExists(const int planID){
    for(Plan &plan : plans){
        if(plan.getPlanID() == planID)
            return true;
    }
    return false;
}

// Auxiliary method
const vector<BaseAction*>& Simulation::getActionsLog() const{
    return actionsLog;
}

// Auxiliary method
const vector<Plan>& Simulation::getPlansVector() const{
    return plans;
}

// Running the settlements vector and outputs the one with the input's name
Settlement& Simulation::getSettlement(const string &settlementName){
    for(Settlement* settlement : settlements){
        if(settlement->getName() == settlementName)
            return *settlement;
    }
    // Only to chill the compiler
    throw runtime_error("Settlement not found");
}

// Running the plans vector and outputs the one with the input's name
Plan& Simulation::getPlan(const int planID){
    for(Plan &plan : plans){
        if(plan.getPlanID() == planID)
            return plan;
    }
    // Only to chill the compiler
    throw runtime_error("Plan not found");
}

// Simulating step for each plan in 'plans' vector 
void Simulation::step(){
    for(Plan &plan : plans)
        plan.step();
}

// Changes isRunning flag
void Simulation::close(){
    isRunning = false;
}

// Changes isRunning flag and prints
void Simulation::open(){
    isRunning = true;
    cout << "The simulation has started" << endl;
}