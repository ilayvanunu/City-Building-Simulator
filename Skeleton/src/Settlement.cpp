#include "Settlement.h"
#include <iostream>

// Auxiliary method to convert enum to string
std::string SettlementTypeToString(SettlementType type){
    switch (type) {
     case SettlementType::VILLAGE: return "VILLAGE";
     case SettlementType::CITY: return "CITY";
     case SettlementType::METROPOLIS: return "METROPOLIS";
     default: return "UNKNOWN";
    }
}

// Auxiliary method to convert string to enum
SettlementType stringToSettlementType(string type){
    SettlementType output;
    if(type == "0")
        output = SettlementType::VILLAGE;
    else if(type == "1")
        output = SettlementType::CITY;
    else
        output = SettlementType::METROPOLIS;
    return output;
}

// Auxiliary method to convert enum to int
int settlementTypeToInt(SettlementType type){
    switch (type) {
     case SettlementType::VILLAGE: return 0;
     case SettlementType::CITY: return 1;
     case SettlementType::METROPOLIS: return 2;
     default: return -1;
    }
}
   
// Constructor
Settlement::Settlement(const string &name, SettlementType type)
: name(name), type(type){}

const string& Settlement::getName() const{
    return name;
}

SettlementType Settlement::getType() const{
    return type;
}

const string Settlement::toString() const{
    string toString = "Settlement Name: " + name + " , Settlement Type: " + SettlementTypeToString(type);
    return toString;
}
  
// Auxiliary method that outputs the SettlementType construction limit
const size_t Settlement::SettlementTypeLimit() const{
    switch(type){
        case SettlementType::VILLAGE: return 1;
        case SettlementType::CITY: return 2;
        case SettlementType::METROPOLIS: return 3;
        default: return 0;
    }
}