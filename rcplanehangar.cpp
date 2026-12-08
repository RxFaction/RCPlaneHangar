/*
Josh Jovovich
Professor Fowler
CISP 400
12/5/26

Homework 6

RC PLANE HANGAR

My program simulates a personalized RC plane hangar using inheritance,
polymorphism, and dynamic memory. The user can manage different RC planes,
view battery and flight information, and generate an organized report about
the aircraft in the hangar.

It is also a mini proof of concept for an iOS app I want to build later with Swift.
*/

#include <iostream>
#include <iomanip>
#include <string>
#include <stdexcept>
#include <limits>

using namespace std;

// Classes 

class Battery
{
private:
    int capacity;       // mAh
    int charge;         // Percentage

public:
    Battery(int capacity, int charge);

    int getCapacity() const;
    int getCharge() const;

    explicit operator int() const;
};

class Aircraft
{
protected:
    string name;
    Battery battery;
    double currentDraw;

public:
    Aircraft(string name, int capacity, int charge, double currentDraw);

    virtual ~Aircraft() = default;

    string getName() const;
    int getBatteryCharge() const;
    int getBatteryCapacity() const;
    double getCurrentDraw() const;

    virtual double estimateFlightTime() const = 0;
    virtual string getType() const = 0;
};

class TrainerPlane : public Aircraft
{
public:
    TrainerPlane(string name, int capacity, int charge, double currentDraw);

    double estimateFlightTime() const override;
    string getType() const override;
};

class SportPlane : public Aircraft
{
public:
    SportPlane(string name, int capacity, int charge, double currentDraw);

    double estimateFlightTime() const override;
    string getType() const override;
};

class Hangar
{
private:
    Aircraft** aircraft;
    int size;
    int capacity;

    void resize();

public:
    Hangar();
    ~Hangar();

    Hangar(const Hangar&) = delete;
    Hangar& operator=(const Hangar&) = delete;

    int getSize() const;

    void addAircraft(Aircraft* newAircraft);
    void removeAircraft(int index);
    
    void displayReport() const;
    void displayFlightReady() const;
};

// Prototypes 

void programGreeting();
void displayMenu();
int getMenuSelection();
void createAircraft(Hangar& hangar, int aircraftType);
void removePlane(Hangar& hangar);

int main()
{
    programGreeting();

    Hangar hangar;

    int choice;
    bool running = true;

    while (running)
    {
        choice = getMenuSelection();

        try
        {
            switch (choice)
            {
                case 1:
                    createAircraft(hangar, 1);
                    break;

                case 2:
                    createAircraft(hangar, 2);
                    break;

                case 3:
                    removePlane(hangar);
                    break;

                case 4:
                    hangar.displayReport();
                    break;

                case 5:
                    hangar.displayFlightReady();
                    break;

                case 6:
                    cout << "\nThank you for using RC Plane Hangar!\n";
                    cout << "Happy flying!\n";

                    running = false;
                    break;
            }
        }
        catch (const exception& e)
        {
            cout << "\nError: " << e.what() << endl;
            cout << "Returning to the main menu.\n";
        }
    }

    return 0;
}

//Definitions

void programGreeting()
{
    cout << "============================================================\n";
    cout << "                  RC Plane Hangar\n";
    cout << "                  By Josh Jovovich\n";
    cout << "============================================================\n\n";

    cout << R"(                               
                              ___                             
                              |* ;                            
            `*-.              |"":                            
             \  \             |"";                            
              .  \            |   :                           
              `   \           |    ;                            
               \   \          |    ;               +.         
                .   \         |     ;               *._`-.      
                `    \        |     :          .-*'  `. `.    
                _\    \.__..--**--...L_   _.-*'      .'`*'    
               /  `*-._\   -.       .-*"*+._       .'         
              :        ``*-._*.     \      _J.   .'           
          .-*'`*-.       ;     `.    \    /   `.'             
      .-*'  _.-*'.     .-'       `-.  `-.:   _.'`-.           
   +*' _.-*'      `..-'             `*-. `**'      `-.        
    `*'          .-'      ._            `*-._         `.      
              .-'         `.`-.____..+-**""'         .*"`.    
         ._.-'          _.-*'':$$$;._$              /     `.  
      .-'  `.      _.-*' `*-.__T$P   `"**--..__    :        `.
.'..-'       \_.-*'                            `"**--..___.-*'
`. `.    _.-*'                                                
  `. `:*'                                                     
    `. `.                                                     
      `
      *)" << "\n\n";

    cout << "Welcome to the RC Plane Hangar!\n";
    cout << "This program manages a collection of RC planes using\n";
    cout << "inheritance, polymorphism, and dynamic memory.\n";
    cout << "You can add, remove, and display planes while\n";
    cout << "tracking battery and estimated flight-time data.\n\n";
}

void displayMenu()
{
    cout << "\n==================== MAIN MENU ====================\n";
    cout << "1. Add trainer plane\n";
    cout << "2. Add sport plane\n";
    cout << "3. Remove a plane\n";
    cout << "4. Display hangar report\n";
    cout << "5. Display flight ready planes\n";
    cout << "6. Exit program\n";
    cout << "===================================================\n";
}

int getMenuSelection()
{
    int choice;

    while (true)
    {
        displayMenu();
        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number from 1 to 6.\n\n";
        }
        else if (choice < 1 || choice > 6)
        {
            cin.ignore(1000, '\n');
            cout << "Selection out of range. Please choose 1 through 6.\n\n";
        }
        else
        {
            cin.ignore(1000, '\n');
            return choice;
        }
    }
}

Battery::Battery(int batteryCapacity, int batteryCharge)
{
    if (batteryCapacity <= 0)
    {
        throw runtime_error("Battery capacity must be greater than 0 mAh.");
    }

    if (batteryCharge < 0 || batteryCharge > 100)
    {
        throw runtime_error("Battery charge must be between 0 and 100 percent.");
    }

    capacity = batteryCapacity;
    charge = batteryCharge;

}

int Battery::getCapacity() const
{
    return capacity;
}

int Battery::getCharge() const
{
    return charge;
}

Battery::operator int() const
{
    return capacity;
}



string Aircraft::getName() const
{
    return name;
}

int Aircraft::getBatteryCapacity() const
{
    return static_cast<int>(battery);
}

int Aircraft::getBatteryCharge() const
{
    return battery.getCharge();
}

double Aircraft::getCurrentDraw() const
{
    return currentDraw;
}



Hangar::Hangar()
{
    size = 0;
    capacity = 2;

    aircraft = new Aircraft*[capacity];
}

Hangar::~Hangar()
{
    for (int i = 0; i < size; i++)
    {
        delete aircraft[i];
    }

    delete[] aircraft;
}

void Hangar::resize()
{
    int newCapacity = capacity * 2;

    Aircraft** newAircraft = new Aircraft*[newCapacity];
 
    for (int i = 0; i < size; i++)
    {
        newAircraft[i] = aircraft[i];
    }

    delete[] aircraft;

    aircraft = newAircraft;
    capacity = newCapacity;
}

void Hangar::addAircraft(Aircraft* newAircraft)
{
    if (newAircraft == nullptr)
    {
        throw runtime_error("Cannot add an invalid aircraft.");
    }

    if (size == capacity)
    {
        resize();
    }

    aircraft[size] = newAircraft;
    size++;
}

void Hangar::removeAircraft(int index)
{
    if (index < 0 || index >= size)
    {
        throw runtime_error("Aircraft index is out of range.");
    }

    delete aircraft[index];

    for (int i = index; i < size - 1; i++)
    {
        aircraft[i] = aircraft[i + 1];
    }

    size--;
    aircraft[size] = nullptr;
}

int Hangar::getSize() const
{
    return size;
}



TrainerPlane::TrainerPlane(string name, int capacity, int charge, double currentDraw)
            : Aircraft(name, capacity, charge, currentDraw)
{

}

SportPlane::SportPlane(string name, int capacity, int charge, double currentDraw)
          : Aircraft(name, capacity, charge, currentDraw)
{

}

string TrainerPlane::getType() const
{
    return "Trainer";
}

string SportPlane::getType() const
{
    return "Sport";
}

double TrainerPlane::estimateFlightTime() const
{
    // trainer planes use a 20% estimated battery reserve
    double availableCharge = battery.getCharge() - 20.0;

    if (availableCharge <= 0)
    {
        return 0.0;
    }

    double ampHours = getBatteryCapacity() / 1000.0;
    double availableCapacity = ampHours * (availableCharge / 100.0);

    return (availableCapacity / currentDraw) * 60.0;
}

double SportPlane::estimateFlightTime() const
{

    // sport planes use a 30% estimated battery reserve
    double availableCharge = battery.getCharge() - 30.0;

    if (availableCharge <= 0)
    {
        return 0.0;
    }

    double ampHours = getBatteryCapacity() / 1000.0;
    double availableCapacity = ampHours * (availableCharge / 100.0);

    return (availableCapacity / currentDraw) * 60.0;
}



Aircraft::Aircraft(string aircraftName, int capacity, int charge, double aircraftCurrentDraw)
        : name(aircraftName), battery(capacity, charge)
{


    if (aircraftCurrentDraw <= 0)
    {
        throw runtime_error("Current draw must be greater than zero.");
    }

    currentDraw = aircraftCurrentDraw;
}

void Hangar::displayReport() const
{
    if (size == 0)
    {
        cout << "\nYour hangar is currently empty.\n";
        return;
    }

    string border(86, '-');

    cout << "\nRC PLANE HANGAR INVENTORY\n\n";

    cout << "+" << border << "+\n";

    cout << "| " << left
         << setw(4) << "ID"
         << setw(22) << "Aircraft"
         << setw(12) << "Type"
         << setw(12) << "mAh"
         << setw(10) << "Charge %"
         << setw(12) << "Current (A)"
         << setw(13) << "Flight (min)"
         << "|\n";

    cout << "+" << border << "+\n";

    for (int i = 0; i < size; i++)
    {
        cout << "| " << left
             << setw(4) << i + 1
             << setw(22) << aircraft[i]->getName().substr(0, 21)
             << setw(12) << aircraft[i]->getType()
             << setw(12) << aircraft[i]->getBatteryCapacity()
             << setw(10) << aircraft[i]->getBatteryCharge()
             << fixed << setprecision(2)
             << setw(12) << aircraft[i]->getCurrentDraw()
             << setw(13) << aircraft[i]->estimateFlightTime()
             << "|\n";
    }

    cout << "+" << border << "+\n";

    cout << "Total aircraft: " << size << endl;
    cout << "Hangar capacity: " << capacity << endl;
}

void Hangar::displayFlightReady() const
{
    int readyCount = 0;

    auto isFlightReady = [](const Aircraft* plane)
    {
        return plane->getBatteryCharge() >= 75 && plane->estimateFlightTime() >= 5.0;
    };

    cout << "\nFLIGHT READY AIRCRAFT\n";
    cout << "==================================================\n";

    for (int i = 0; i < size; i++)
    {
        if (isFlightReady(aircraft[i]))
        {
            cout << aircraft[i]->getName()
                 << " | Battery: "
                 << aircraft[i]->getBatteryCharge() << "%"
                 << " | Estimated flight: "
                 << fixed << setprecision(2)
                 << aircraft[i]->estimateFlightTime()
                 << " min\n";

            readyCount++;
        }
    }

    if (readyCount == 0)
    {
        cout << "No aircraft meet the flight readiness criteria.\n";
        cout << "Criteria: Minimum 75% battery and 5 minutes of estimated flight time.\n";
    }

    cout << "==================================================\n";
    cout << "Flight ready aircraft: " << readyCount << "/" << size << endl;
}

void createAircraft(Hangar& hangar, int aircraftType)
{
    string name;
    int batteryCapacity;
    int batteryCharge;
    double currentDraw;

    cout << "\nEnter aircraft name: ";
    getline(cin, name);

    cout << "Enter battery capacity (mAh): ";
    cin >> batteryCapacity;

    cout << "Enter battery charge (%): ";
    cin >> batteryCharge;

    cout << "Enter average current draw (amps): ";
    cin >> currentDraw;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        throw runtime_error("Invalid aircraft specifications.");
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (name.empty())
    {
        throw runtime_error("Aircraft name cannot be empty.");
    }

    Aircraft* newPlane = nullptr;

    if (aircraftType == 1)
    {
        newPlane = new TrainerPlane(name, batteryCapacity, batteryCharge, currentDraw);
    }
    else if (aircraftType == 2)
    {
        newPlane = new SportPlane(name, batteryCapacity, batteryCharge, currentDraw);
    }
    else
    {
        throw runtime_error("Invalid aircraft type.");
    }

    try
    {
        hangar.addAircraft(newPlane);
    }
    catch (...)
    {
        delete newPlane;
        throw;
    }

    cout << "\n" << name << " successfully added to your hangar!\n";
}

void removePlane(Hangar& hangar)
{
    if (hangar.getSize() == 0)
    {
        cout << "\nYour hangar is currently empty.\n";
        return;
    }

    hangar.displayReport();

    int planeID;

    cout << "\nEnter the ID of the plane to remove: ";
    cin >> planeID;

    if (cin.fail())
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        throw runtime_error("Invalid aircraft ID.");
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    if (planeID < 1 || planeID > hangar.getSize())
    {
        throw runtime_error("Aircraft ID is out of range.");
    }

    hangar.removeAircraft(planeID - 1);

    cout << "\nAircraft successfully removed from your hangar!\n";
}

