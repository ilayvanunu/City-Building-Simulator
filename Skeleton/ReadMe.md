# City Building Simulator

**A C++ simulation of reconstruction planning for settlements**, featuring object-oriented design, multiple selection policies, and user-driven interaction via actions such as `step`, `plan`, `facility`, and more.

---

## 1. Key Features
- Simulation of settlements, facilities, and reconstruction plans, with both logical and performance constraints.
- **Object-oriented design in C++**, including full support for the Rule of Five (constructors, destructors, move/copy).
- Multiple **selection policies**: naive, balanced, economy-first, sustainability-first.
- Comprehensive **user interaction** through typed actions: `step`, `plan`, `settlement`, `facility`, `planStatus`, `changePolicy`, `log`, `backup`, `restore`, `close`.
- **Memory safety**, modularity, and clean build with GNU make and Valgrind compatibility.

---

## 2. System Requirements
- A **Unix-like environment** (required for department testing).  
- **g++** compiler (C++11 support)  
- **GNU Make**  
- Optional: **Valgrind** to verify memory safety

---

## 3. Installation & Build
Clone the repo and build:
```bash
git clone <repo-url>

---

## 4. Project Structure

```
City_Building_Simulator/
├── config_file.txt               ← initial configuration
└── Skeleton/
    ├── include/                  ← header files for classes
    ├── src/                      ← source code including Simulation, Actions, etc.
    ├── makefile                  ← build script
    └── bin/
        └── simulation            ← compiled executable

```

---

## 4. Example Run

### Example Config
```txt
settlement KfarSPL 0
settlement KiryatSPL 2

facility hospital 0 4 5 2 1
facility market 1 3 1 5 1
facility solarFarm 2 3 2 1 5

plan KfarSPL eco
plan KiryatSPL bal
```

### User Interaction
```txt
The simulation has started
step 1
planStatus 0
planStatus 1
settlement anotherVillage 0
backup
plan anotherVillage bal
step 2
planStatus 2
close
```

### Sample Output
```txt
PlanID: 2
SettlementName: anotherVillage
LifeQualityScore: 1
EconomyScore: 1
EnvironmentScore: 1
```

---

## 5. Technologies Used
- C++ (11) for core implementation
- GNU Make for build automation
- Standard Template Library (STL) and OOP fundamentals
- Rule of Five memory management
- Valgrind compatibility for runtime memory checks

---

## 7. Programming Concepts Demonstrated
- **OOP structure:** inheritance, abstract actions, and polymorphism
- **Memory management:** custom constructors, copies, moves and destructors
- **Command parsing:** reading config file, executing typed actions dynamically
cd City_Building_Simulator/Skeleton
make
