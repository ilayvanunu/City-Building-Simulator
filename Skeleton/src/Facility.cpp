#include "Facility.h"
#include <iostream>

// Auxiliary method to convert enum to string
std::string FacilityStatusToString(FacilityStatus status){
    switch (status) {
     case FacilityStatus::UNDER_CONSTRUCTIONS: return "UNDER_CONSTRUCTIONS";
     case FacilityStatus::OPERATIONAL: return "OPERATIONAL";
     default: return "UNKNOWN";
    }
}

// Auxiliary method to convert enum to string
std::string FacilityCategoryToString(FacilityCategory category){
    switch (category) {
     case FacilityCategory::LIFE_QUALITY: return "LIFE QUALITY";
     case FacilityCategory::ECONOMY: return "ECONOMY";
     case FacilityCategory::ENVIRONMENT: return "ENVIRONMENT";
     default: return "UNKNOWN";
    }
}

// Auxiliary method to convert string to enum
FacilityCategory stringToFacilityCategory(string category){
    FacilityCategory output;
    if(category == "0")
        output = FacilityCategory::LIFE_QUALITY;
    else if(category == "1")
        output = FacilityCategory::ECONOMY;
    else
        output = FacilityCategory::ENVIRONMENT;
    return output;
}

// Constructor - FacilityType
FacilityType::FacilityType(const string &name, const FacilityCategory category, const int price, const int lifeQuality_score, const int economy_score, const int environment_score)
: name(name), category(category), price(price), lifeQuality_score(lifeQuality_score), economy_score(economy_score), environment_score(environment_score){}

// Copy Constructor - FacilityType
FacilityType::FacilityType(const FacilityType &other)
: name(other.name), category(other.category), price(other.price), lifeQuality_score(other.lifeQuality_score), economy_score(other.economy_score), environment_score(other.environment_score){}

const string& FacilityType::getName() const{
    return name; 
 }

 int FacilityType::getCost() const{
    return price;
 }

 int FacilityType::getLifeQualityScore() const{
    return lifeQuality_score;
 }

 int FacilityType::getEnvironmentScore() const{
    return environment_score;
 }

 int FacilityType::getEconomyScore() const{
    return economy_score;
 }

FacilityCategory FacilityType::getCategory() const{
    return category;
 }

// Constructor 1 - Facility
Facility::Facility(const string &name, const string &settlementName, const FacilityCategory category, const int price, const int lifeQuality_score, const int economy_score, const int environment_score)
: FacilityType(name,category, price, lifeQuality_score, economy_score, environment_score),settlementName(settlementName), status(FacilityStatus::UNDER_CONSTRUCTIONS), timeLeft(price){}

// Constructor 2 - Facility
Facility::Facility(const FacilityType &type, const string &settlementName)
: FacilityType(type), settlementName(settlementName), status(FacilityStatus::UNDER_CONSTRUCTIONS), timeLeft(type.getCost()){}

const string& Facility::getSettlementName() const{
    return settlementName;
}

const int Facility::getTimeLeft() const{
    return timeLeft;
}

// Reduces 'timeLeft' by 1 and changes the status if the construction has done
FacilityStatus Facility::step(){
    if(timeLeft > 0)
        timeLeft--;
    if(timeLeft == 0)
        setStatus(FacilityStatus::OPERATIONAL);
    return status;
}

void  Facility::setStatus(FacilityStatus status){
    this->status = status;
}

const FacilityStatus& Facility::getStatus() const{
    return status;
}

const string Facility::toString() const{
    string toString = "Facility Name: " + name + "\n"
                    + "Category: " + FacilityCategoryToString(category) + "\n"
                    + "Price: " + std::to_string(price) + "\n"
                    + "Life Quality Score: " +  std::to_string(lifeQuality_score) + "\n"
                    + "Economy Score: " + std::to_string(economy_score) + "\n"
                    + "Environment Score: " + std::to_string(environment_score) + "\n"
                    + "Settlement Name: " + settlementName + "\n"
                    + "Facility Status: " + FacilityStatusToString(status) + "\n"
                    + "Time Left: " + std::to_string(timeLeft);
    return toString;
}