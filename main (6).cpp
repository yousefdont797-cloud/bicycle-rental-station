#include "BicycleRental.h"

namespace project11 {

RentalHours::RentalHours() {
    hours = 1;
}

RentalHours::RentalHours(int h) {
    if (h >= 1 && h <= 8)
        hours = h;
    else
        hours = 1;
}

int RentalHours::getHours() const {
    return hours;
}

bool RentalHours::operator==(const RentalHours& other) const {
    return hours == other.hours;
}

ostream& operator<<(ostream& out, const RentalHours& r) {
    out << r.hours;
    return out;
}

Bicycle::Bicycle() {
    id = 0;
    label = "Unknown";
    available = true;
}

Bicycle::Bicycle(int i, string name) {
    id = i;
    label = name;
    available = true;
}

int Bicycle::getID() const {
    return id;
}

bool Bicycle::isAvailable() const {
    return available;
}

void Bicycle::setAvailable(bool value) {
    this->available = value;
}

void Bicycle::setDuration(const RentalHours& h) {
    duration = h;
}

RentalHours Bicycle::getDuration() const {
    return duration;
}

void Bicycle::showCommon() const {
    cout << "ID: " << id << endl;
    cout << "Name: " << label << endl;
    cout << "Available: "
         << (available ? "Yes" : "No") << endl;
}

void Bicycle::show() const {
    showCommon();
}

Bicycle::~Bicycle() {
}

CityBicycle::CityBicycle() : Bicycle() {
    gearCount = 1;
}

CityBicycle::CityBicycle(int id, string name, int gears)
    : Bicycle(id, name) {
    gearCount = gears;
}

void CityBicycle::show() const {
    showCommon();
    cout << "Type: City Bicycle" << endl;
    cout << "Gears: " << gearCount << endl;
}

ElectricBicycle::ElectricBicycle() : Bicycle() {
    battery = 0;
}

ElectricBicycle::ElectricBicycle(int id, string name, int b)
    : Bicycle(id, name) {
    if (b >= 0 && b <= 100)
        battery = b;
    else
        battery = 0;
}

int ElectricBicycle::getBattery() const {
    return battery;
}

void ElectricBicycle::show() const {
    showCommon();
    cout << "Type: Electric Bicycle" << endl;
    cout << "Battery: " << battery << "%" << endl;
}

Rider::Rider(int i, string n) {
    id = i;
    name = n.empty() ? "Unknown" : n;
}

int Rider::getID() const {
    return id;
}

string Rider::getName() const {
    return name;
}

int RentalRegister::totalRentals = 0;

RentalRegister::RentalRegister() {
    activeRentals = 0;
    collectedFees = 0;
}

void RentalRegister::addRental(double fee) {
    activeRentals++;
    collectedFees += fee;
    totalRentals++;
}

void RentalRegister::finishRental() {
    if (activeRentals > 0)
        activeRentals--;
}

int RentalRegister::getActiveRentals() const {
    return activeRentals;
}

double RentalRegister::getCollectedFees() const {
    return collectedFees;
}

int RentalRegister::getTotalRentals() {
    return totalRentals;
}

RentalStation::RentalStation(Rider& r) : rider(r) {
}

Bicycle* RentalStation::findBicycle(int id) const {
    for (Bicycle* b : bicycles) {
        if (b->getID() == id)
            return b;
    }
    return nullptr;
}

bool RentalStation::addBicycle(Bicycle* b) {
    if (b == nullptr || b->getID() <= 0)
        return false;

    if (findBicycle(b->getID()) != nullptr)
        return false;

    bicycles.push_back(b);
    return true;
}

void RentalStation::rent(int id) {
    rent(id, 1);
}

void RentalStation::rent(int id, int hours) {
    Bicycle* b = findBicycle(id);

    if (b == nullptr) {
        cout << "Bicycle not found." << endl;
        return;
    }

    RentalHours duration(hours);

    if (hours < 1 || hours > 8) {
        cout << "Invalid rental hours." << endl;
        return;
    }

    if (!b->isAvailable()) {
        cout << "Bicycle is already rented." << endl;
        return;
    }

    ElectricBicycle* electric =
        dynamic_cast<ElectricBicycle*>(b);

    if (electric != nullptr && electric->getBattery() < 30) {
        cout << "Battery is too low." << endl;
        return;
    }

    double price;

    if (electric != nullptr)
        price = 2000 * duration.getHours();
    else
        price = 1000 * duration.getHours();

    b->setAvailable(false);
    b->setDuration(duration);

    registerData.addRental(price);

    cout << "Rental accepted!" << endl;
    cout << "Rider: " << rider.getName() << endl;
    cout << "Hours: " << duration << endl;
    cout << "Fee: " << price << " IQD" << endl;
}

void RentalStation::returnBicycle(int id) {
    Bicycle* b = findBicycle(id);

    if (b == nullptr) {
        cout << "Bicycle not found." << endl;
        return;
    }

    if (b->isAvailable()) {
        cout << "This bicycle was not rented." << endl;
        return;
    }

    b->setAvailable(true);
    registerData.finishRental();

    cout << "Bicycle returned successfully." << endl;
}

void RentalStation::showBicycles() const {
    for (Bicycle* b : bicycles) {
        b->show();
        cout << "----------------" << endl;
    }
}

void RentalStation::showReport() const {
    cout << "\nRental Report" << endl;
    cout << "Active Rentals: "
         << registerData.getActiveRentals() << endl;

    cout << "Collected Fees: "
         << registerData.getCollectedFees() << " IQD" << endl;

    cout << "Total Rentals: "
         << RentalRegister::getTotalRentals() << endl;
}

void printBicycle(const Bicycle& b) {
    b.show();
}

}
