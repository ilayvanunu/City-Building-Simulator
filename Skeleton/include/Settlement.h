#pragma once
#include <string>
#include <vector>
using std::string;
using std::vector;

class Facility;

enum class SettlementType {
    VILLAGE,
    CITY,
    METROPOLIS,
};

// Auxiliary method to convert enum to string
std::string SettlementTypeToString(SettlementType type);

// Auxiliary method to convert string to enum
SettlementType stringToSettlementType(string type);

// Auxiliary method to convert enum to int
int settlementTypeToInt(SettlementType type);

class Settlement {
    public:
        Settlement(const string &name, SettlementType type);
        const string &getName() const;
        SettlementType getType() const;
        const string toString() const;
        const size_t SettlementTypeLimit() const;

        private:
            const string name;
            SettlementType type;
};