#ifndef BICYCLERENTAL_H
#define BICYCLERENTAL_H

#include <iostream>
#include <string>
#include <vector>
using namespace std;

namespace project11 {

class RentalHours {
private:
    int hours;

public:
    RentalHours();
    explicit RentalHours(int h);

    int getHours() const;
    bool operator==(const RentalHours& other) const;

    friend ostream& operator<<(ostream& out,
                               const RentalHours& r);
};

class Bicycle {
private:
    int id;
    string label;
    bool available;
    RentalHours duration;

protected:
    void showCommon() const;

public:
    Bicycle();
    Bicycle(int i, string name);

    int getID() const;
    bool isAvailable() const;
    void setAvailable(bool value);
    void setDuration(const RentalHours& h);
    RentalHours getDuration() const;

    virtual void show() const;
    virtual ~Bicycle();
};

class CityBicycle : public Bicycle {
private:
    int gearCount;

public:
    CityBicycle();
    CityBicycle(int id, string name, int gears);

    void show() const override;
};

class ElectricBicycle : public Bicycle {
private:
    int battery;

public:
    ElectricBicycle();
    ElectricBicycle(int id, string name, int b);

    int getBattery() const;
    void show() const override;
};

class Rider {
private:
    int id;
    string name;

public:
    Rider(int i, string n);

    int getID() const;
    string getName() const;
};

class RentalRegister {
private:
    int activeRentals;
    double collectedFees;
    static int totalRentals;

public:
    RentalRegister();

    void addRental(double fee);
    void finishRental();

    int getActiveRentals() const;
    double getCollectedFees() const;

    static int getTotalRentals();
};

class RentalStation {
private:
    RentalRegister registerData;
    vector<Bicycle*> bicycles;
    Rider& rider;

    Bicycle* findBicycle(int id) const;

public:
    RentalStation(Rider& r);

    bool addBicycle(Bicycle* b);

    void rent(int id);
    void rent(int id, int hours);

    void returnBicycle(int id);

    void showBicycles() const;
    void showReport() const;
};

void printBicycle(const Bicycle& b);

}

#endif
