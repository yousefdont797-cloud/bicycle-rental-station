#include "BicycleRental.h"
using namespace project11;

int main() {

	Rider rider(1, "Yousef");

	CityBicycle city(101, "City Bike", 6);
	ElectricBicycle electric(102, "Electric Bike", 50);
	ElectricBicycle weakBike(103, "Weak Bike", 20);

	RentalStation station(rider);

	station.addBicycle(&city);
	station.addBicycle(&electric);
	station.addBicycle(&weakBike);

	cout << "BICYCLE RENTAL STATION" << endl;

	cout << "\nAvailable Bicycles:" << endl;
	station.showBicycles();

	cout << "\nExample 1: Electric Bicycle" << endl;
	station.rent(102, 2);

	cout << "\nExample 2: Low Battery" << endl;
	station.rent(103, 2);

	cout << "\nExample 3: City Bicycle" << endl;
	station.rent(101);

	cout << "\nExample 4: Return Bicycle" << endl;
	station.returnBicycle(102);

	cout << "\nExample 5: Return Same Bicycle Again" << endl;
	station.returnBicycle(102);

	cout << "\nFinal Report:" << endl;
	station.showReport();

	cout << "\nRuntime Polymorphism:" << endl;

	Bicycle* bikes[2];

	bikes[0] = &city;
	bikes[1] = &electric;

	for (int i = 0; i < 2; i++) {
		printBicycle(*bikes[i]);
		cout << "----------------" << endl;
	}

	cout << "\nOperator Overloading:" << endl;

	RentalHours h1(2);
	RentalHours h2(2);

	if (h1 == h2)
		cout << "Both rental durations are equal." << endl;

	cout << "Rental Hours: " << h1 << endl;

	cout << "\nCopy Example:" << endl;

	RentalHours original(2);
	RentalHours copied = original;

	cout << "Original: " << original << endl;
	cout << "Copied: " << copied << endl;

	Bicycle sliced = city;

	cout << "\nBase Class Copy:" << endl;
	sliced.show();

	return 0;
}
