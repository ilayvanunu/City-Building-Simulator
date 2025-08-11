#include "SelectionPolicy.h"
#include <cmath>
#include <limits.h>
#include <algorithm>

using namespace std;

//---------------------------------- NAIVE SELECTION -------------------------------------------

// Default Constructor - Initialize 'lastSelectedIndex' to -1
NaiveSelection::NaiveSelection() : lastSelectedIndex(-1){}

// Promote 'lastSelectedIndex' and returns the next 'FacilityType'
const FacilityType& NaiveSelection::selectFacility(const vector<FacilityType>& facilitiesOptions){
    lastSelectedIndex++;
    // if we have got to end of the vector, we go back to index 0
    lastSelectedIndex = lastSelectedIndex % facilitiesOptions.size();
    return facilitiesOptions[lastSelectedIndex];
}

const string NaiveSelection::toString() const{
    string toString = "nve";
    return toString;
}

// clone method we wrote in the lecture
NaiveSelection* NaiveSelection::clone() const{
    return new NaiveSelection(*this);
}

// --------------------------------- BALANCED SELECTION ----------------------------------------

// Constructor
BalancedSelection::BalancedSelection(int LifeQualityScore, int EconomyScore, int EnvironmentScore)
: LifeQualityScore(LifeQualityScore), EconomyScore(EconomyScore), EnvironmentScore(EnvironmentScore){}

const FacilityType& BalancedSelection::selectFacility(const vector<FacilityType>& facilitiesOptions){
    int indexOfChosenFacility = 0; //initialize index that will contain the place of the chosen facility at the vector 
    int distance = INT_MAX; //according distance we will know who is the facility that minimizes the difference between the maximun and minimun scores

    for(size_t i = 0; i < facilitiesOptions.size() && distance != 0; i++){
        //currents fields of the scores if it was the chosen facility for the further calculation
        int currLifeQualityScore = LifeQualityScore + facilitiesOptions[i].getLifeQualityScore();
        int currEconomyScore = EconomyScore + facilitiesOptions[i].getEconomyScore();
        int currEnvirnmentScore = EnvironmentScore + facilitiesOptions[i].getEnvironmentScore();
        
        //calculation the distance of the current facility 
        int currDistasnce = max({abs(currLifeQualityScore - currEconomyScore),
                                abs(currLifeQualityScore - currEnvirnmentScore),
                                abs(currEconomyScore - currEnvirnmentScore)});
        
        //checking if this facility better then the previous and updating as needed
        if(currDistasnce < distance){
            distance = currDistasnce;
            indexOfChosenFacility = i;
        }  
    }
    // updating the fields of the class
    LifeQualityScore += facilitiesOptions[indexOfChosenFacility].getLifeQualityScore();
    EconomyScore += facilitiesOptions[indexOfChosenFacility].getEconomyScore();
    EnvironmentScore += facilitiesOptions[indexOfChosenFacility].getEnvironmentScore();

    return facilitiesOptions[indexOfChosenFacility];
}

const string BalancedSelection::toString() const{
    string toString = "bal";
    return toString;
}

// clone method we wrote in the lecture
BalancedSelection* BalancedSelection::clone() const{
    return new BalancedSelection(*this);
}

// ----------------------------------- ECONOMY SELECTION --------------------------------------

// Default Constructor - Initialize 'lastSelectedIndex' to -1
EconomySelection::EconomySelection() : lastSelectedIndex(-1){}

const FacilityType& EconomySelection::selectFacility(const vector<FacilityType>& facilitiesOptions){
    lastSelectedIndex++;
     // if we have got to end of the vector, we go back to index 0
    lastSelectedIndex = lastSelectedIndex % facilitiesOptions.size();

    // Promote 'lastSelectedIndex' and stops when it gets to the next ECONOMY Facility
    while(facilitiesOptions[lastSelectedIndex].getCategory() != FacilityCategory::ECONOMY){
        lastSelectedIndex++;
         // if we have got to end of the vector, we go back to index 0
        lastSelectedIndex = lastSelectedIndex % facilitiesOptions.size();
    }
    return facilitiesOptions[lastSelectedIndex];
}

const string EconomySelection::toString() const{
    string toString = "eco";
    return toString;
}

// clone method we wrote in the lecture
EconomySelection* EconomySelection::clone() const{
    return new EconomySelection(*this);
}

// ---------------------------------- SUSTAINIBILITY SELECTION ---------------------------------

// Default Constructor - Initialize 'lastSelectedIndex' to -1
SustainabilitySelection::SustainabilitySelection() : lastSelectedIndex(-1){}

const FacilityType& SustainabilitySelection::selectFacility(const vector<FacilityType>& facilitiesOptions){
    lastSelectedIndex++;
     // if we have got to end of the vector, we go back to index 0
    lastSelectedIndex = lastSelectedIndex % facilitiesOptions.size();
    
    // Promote 'lastSelectedIndex' and stops when it gets to the next ENVIRONMENT Facility
    while(facilitiesOptions[lastSelectedIndex].getCategory() != FacilityCategory::ENVIRONMENT){
        lastSelectedIndex++;
         // if we have got to end of the vector, we go back to index 0
        lastSelectedIndex = lastSelectedIndex % facilitiesOptions.size();
    }
    return facilitiesOptions[lastSelectedIndex];
}

const string SustainabilitySelection::toString() const{
    string toString = "env";
    return toString;
}

// clone method we wrote in the lecture
SustainabilitySelection* SustainabilitySelection::clone() const{
    return new SustainabilitySelection(*this);
}