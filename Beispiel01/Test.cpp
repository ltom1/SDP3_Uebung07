#include "gtest/gtest.h"

#include <vld.h>
#include <sstream>

#include "CarRental.h"
#include "CompactCarBase.h"
#include "MidSizeCarBase.h"
#include "PremiumCarBase.h"
#include "SUVCarBase.h"
#include "MatrixLED.h"
#include "CruiseControl.h"
#include "Navigation.h"
#include "ACUnit.h"


using namespace std;

static const size_t compactCarPrice = 1639;
static const size_t midSizeCarPrice = 2115;
static const size_t premiumCarPrice = 4711;
static const size_t suvCarPrice = 2989;

static const size_t matrixLEDPrice = 49;
static const size_t cruiseControlPrice = 74;
static const size_t navigationPrice = 67;
static const size_t acUnitPrice = 99;

/////////////////////////////////////////////////////////////////////////////

TEST(CarRental, nullptr) {
	CarRental rental;

	try {
		rental.Add(nullptr);
		FAIL();
	}
	catch (std::invalid_argument const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was nullptr");
	}

	try {
		rental.Back(nullptr);
		FAIL();
	}
	catch (std::runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was not found");
	}

	try {
		rental.Reserve(nullptr);
		FAIL();
	}
	catch (std::runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was not found");
	}
}

TEST(CarRental, Empty) {
	ostringstream ost;
	CarRental rental;

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "");
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "");
	ost.str("");

	EXPECT_TRUE(rental.GetAvailable("", "").empty());
	EXPECT_TRUE(rental.GetReserved("", "").empty());
}

TEST(CarRental, SingleCar) {
	ostringstream ost;
	CarRental rental;

	CompactCarBase::UPtr base = make_unique<CompactCarBase>("VW", "Golf 4");
	Navigation::UPtr nav = make_unique<Navigation>(move(base));

	rental.Add(move(nav));

	EXPECT_EQ(rental.GetAvailable("", "").size(), 0);
	EXPECT_EQ(rental.GetReserved("", "").size(), 0);

	EXPECT_EQ(rental.GetAvailable("VW", "Golf 4").size(), 1);
	EXPECT_EQ(rental.GetReserved("VW", "Golf 4").size(), 0);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "Compact Car: VW Golf 4\nThis car has the following Features:\nNavigation\n\n");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");

	try {
		rental.Back(rental.GetAvailable("VW", "Golf 4").front());
		FAIL();
	}
	catch (std::runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was not found");
	}

	rental.Reserve(rental.GetAvailable("VW", "Golf 4").front());

	EXPECT_EQ(rental.GetAvailable("", "").size(), 0);
	EXPECT_EQ(rental.GetReserved("", "").size(), 0);

	EXPECT_EQ(rental.GetAvailable("VW", "Golf 4").size(), 0);
	EXPECT_EQ(rental.GetReserved("VW", "Golf 4").size(), 1);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "Compact Car: VW Golf 4\nThis car has the following Features:\nNavigation\n\n");
	cout << ost.str();
	ost.str("");

	try {
		rental.Reserve(rental.GetReserved("VW", "Golf 4").front());
		FAIL();
	}
	catch (std::runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was not found");
	}

	rental.Back(rental.GetReserved("VW", "Golf 4").front());

	EXPECT_EQ(rental.GetAvailable("", "").size(), 0);
	EXPECT_EQ(rental.GetReserved("", "").size(), 0);

	EXPECT_EQ(rental.GetAvailable("VW", "Golf 4").size(), 1);
	EXPECT_EQ(rental.GetReserved("VW", "Golf 4").size(), 0);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "Compact Car: VW Golf 4\nThis car has the following Features:\nNavigation\n\n");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");
}

TEST(CarRental, SameCar) {
	ostringstream ost;
	CarRental rental;

	PremiumCarBase::UPtr base1 = make_unique<PremiumCarBase>("Audi", "RS5");
	PremiumCarBase::UPtr base2 = make_unique<PremiumCarBase>("Audi", "RS5");
	ACUnit::UPtr feat1 = make_unique<ACUnit>(move(base1));
	MatrixLED::UPtr feat2 = make_unique<MatrixLED>(move(base2));

	rental.Add(move(feat1));
	rental.Add(move(feat2));

	EXPECT_EQ(rental.GetAvailable("", "").size(), 0);
	EXPECT_EQ(rental.GetReserved("", "").size(), 0);

	EXPECT_EQ(rental.GetAvailable("Audi", "Golf 4").size(), 0);
	EXPECT_EQ(rental.GetAvailable("VW", "RS5").size(), 0);
	EXPECT_EQ(rental.GetReserved("Audi", "Golf 4").size(), 0);
	EXPECT_EQ(rental.GetReserved("VW", "RS5").size(), 0);

	EXPECT_EQ(rental.GetAvailable("Audi", "RS5").size(), 2);
	EXPECT_EQ(rental.GetReserved("Audi", "RS5").size(), 0);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\nAC Unit\n\nPremium Car: Audi RS5\nThis car has the following Features:\nMatrix LED\n\n");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");

	rental.Reserve(rental.GetAvailable("Audi", "RS5").front());

	EXPECT_EQ(rental.GetAvailable("Audi", "RS5").size(), 1);
	EXPECT_EQ(rental.GetReserved("Audi", "RS5").size(), 1);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\nMatrix LED\n\n");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\nAC Unit\n\n");
	cout << ost.str();
	ost.str("");

	rental.Reserve(rental.GetAvailable("Audi", "RS5").front());

	EXPECT_EQ(rental.GetAvailable("Audi", "RS5").size(), 0);
	EXPECT_EQ(rental.GetReserved("Audi", "RS5").size(), 2);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\nAC Unit\n\nPremium Car: Audi RS5\nThis car has the following Features:\nMatrix LED\n\n");
	cout << ost.str();
	ost.str("");

	rental.Back(rental.GetReserved("Audi", "RS5").front());

	EXPECT_EQ(rental.GetAvailable("Audi", "RS5").size(), 1);
	EXPECT_EQ(rental.GetReserved("Audi", "RS5").size(), 1);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\nAC Unit\n\n");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\nMatrix LED\n\n");
	cout << ost.str();
	ost.str("");
}

TEST(CarRental, MultipleCars) {
	ostringstream ost;
	CarRental rental;

	CompactCarBase::UPtr compact = make_unique<CompactCarBase>("Compact", "1");
	MidSizeCarBase::UPtr midsize = make_unique<MidSizeCarBase>("MidSize", "1");
	PremiumCarBase::UPtr premium = make_unique<PremiumCarBase>("Premium", "1");
	SUVCarBase::UPtr suv = make_unique<SUVCarBase>("SUV", "1");

	ACUnit::UPtr ac = make_unique<ACUnit>(move(compact));
	Navigation::UPtr nav = make_unique<Navigation>(move(midsize));
	MatrixLED::UPtr matrix = make_unique<MatrixLED>(move(premium));
	CruiseControl::UPtr cruise = make_unique<CruiseControl>(move(suv));

	rental.Add(move(ac));
	rental.Add(move(nav));
	rental.Add(move(matrix));
	rental.Add(move(cruise));

	EXPECT_EQ(rental.GetAvailable("", "").size(), 0);
	EXPECT_EQ(rental.GetReserved("", "").size(), 0);

	EXPECT_EQ(rental.GetAvailable("Compact", "1").size(), 1);
	EXPECT_EQ(rental.GetReserved("Compact", "1").size(), 0);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "Compact Car: Compact 1\nThis car has the following Features:\nAC Unit\n\nMid-size Car: MidSize 1\nThis car has the following Features:\nNavigation\n\nPremium Car: Premium 1\nThis car has the following Features:\nMatrix LED\n\nSUV Car: SUV 1\nThis car has the following Features:\nCruise control\n\n");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");

	rental.Reserve(rental.GetAvailable("Compact", "1").front());
	rental.Reserve(rental.GetAvailable("MidSize", "1").front());
	rental.Reserve(rental.GetAvailable("Premium", "1").front());
	rental.Reserve(rental.GetAvailable("SUV", "1").front());

	EXPECT_EQ(rental.GetAvailable("", "").size(), 0);
	EXPECT_EQ(rental.GetReserved("", "").size(), 0);

	EXPECT_EQ(rental.GetAvailable("SUV", "1").size(), 0);
	EXPECT_EQ(rental.GetReserved("SUV", "1").size(), 1);

	rental.PrintAvailable(ost);
	EXPECT_EQ(ost.str(), "");
	cout << ost.str();
	ost.str("");

	rental.PrintReserved(ost);
	EXPECT_EQ(ost.str(), "Compact Car: Compact 1\nThis car has the following Features:\nAC Unit\n\nMid-size Car: MidSize 1\nThis car has the following Features:\nNavigation\n\nPremium Car: Premium 1\nThis car has the following Features:\nMatrix LED\n\nSUV Car: SUV 1\nThis car has the following Features:\nCruise control\n\n");
	cout << ost.str();
	ost.str("");
}

TEST(CarRental, ForeignCar) {
	CarRental bmwOnly;

	PremiumCarBase::UPtr bmw = make_unique<PremiumCarBase>("BMW", "X1");
	CompactCarBase::UPtr fiat = make_unique<CompactCarBase>("Fiat", "Multipla");

	bmwOnly.Add(move(bmw));

	try {
		bmwOnly.Reserve(fiat.get());
		FAIL();
	}
	catch (runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was not found");
	}

	try {
		bmwOnly.Back(fiat.get());
		FAIL();
	}
	catch (runtime_error const& ex) {
		EXPECT_STREQ(ex.what(), "Provided car was not found");
	}
}

/////////////////////////////////////////////////////////////////////////////

TEST(Decorator, Multiple) {
	ostringstream ost;
	MidSizeCarBase::UPtr base = make_unique<MidSizeCarBase>("Skoda", "Fabia");

	CruiseControl::UPtr cc = make_unique<CruiseControl>(std::move(base));
	Navigation::UPtr nav = make_unique<Navigation>(std::move(cc));
	MatrixLED::UPtr matrix = make_unique<MatrixLED>(std::move(nav));
	ACUnit::UPtr ac = make_unique<ACUnit>(std::move(matrix));

	ac->Print(ost);
	EXPECT_EQ(ost.str(), "Mid-size Car: Skoda Fabia\nThis car has the following Features:\nCruise control, Navigation, Matrix LED, AC Unit\n\n");
	cout << ost.str();
	ost.str("");

	EXPECT_EQ(ac->GetManufacturer(), "Skoda");
	EXPECT_EQ(ac->GetType(), "Fabia");
	EXPECT_EQ(ac->GetPrice(), acUnitPrice + matrixLEDPrice + navigationPrice + cruiseControlPrice + midSizeCarPrice);
}

TEST(Decorator, Duplicate) {
	ostringstream ost;
	MidSizeCarBase::UPtr base = make_unique<MidSizeCarBase>("Skoda", "Fabia");

	CruiseControl::UPtr cc1 = make_unique<CruiseControl>(std::move(base));
	CruiseControl::UPtr cc2 = make_unique<CruiseControl>(std::move(cc1));
	CruiseControl::UPtr cc3 = make_unique<CruiseControl>(std::move(cc2));
	CruiseControl::UPtr cc4 = make_unique<CruiseControl>(std::move(cc3));

	cc4->Print(ost);
	EXPECT_EQ(ost.str(), "Mid-size Car: Skoda Fabia\nThis car has the following Features:\nCruise control, Cruise control, Cruise control, Cruise control\n\n");
	cout << ost.str();
	ost.str("");

	EXPECT_EQ(cc4->GetManufacturer(), "Skoda");
	EXPECT_EQ(cc4->GetType(), "Fabia");
	EXPECT_EQ(cc4->GetPrice(), 4 * cruiseControlPrice + midSizeCarPrice);
}

/////////////////////////////////////////////////////////////////////////////

TEST(CompactCarBase, Getter) {

	CompactCarBase const car1("VW", "Polo");
	CompactCarBase::UPtr const car2 = make_unique<CompactCarBase>("Nissan", "Micra");

	EXPECT_EQ(car1.GetManufacturer(), "VW");
	EXPECT_EQ(car1.GetType(), "Polo"); // juckt dein POLOch auch so?
	EXPECT_EQ(car1.GetPrice(), compactCarPrice);

	EXPECT_EQ(car2->GetManufacturer(), "Nissan");
	EXPECT_EQ(car2->GetType(), "Micra");
	EXPECT_EQ(car2->GetPrice(), compactCarPrice);
}

TEST(CompactCarBase, Print) {
	ostringstream ost;

	CompactCarBase car1("Fiat", "Punto");
	CompactCarBase::UPtr const car2 = make_unique<CompactCarBase>("Honda", "e");

	car1.Print(ost);
	EXPECT_EQ(ost.str(), "Compact Car: Fiat Punto\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");

	car2->Print(ost);
	EXPECT_EQ(ost.str(), "Compact Car: Honda e\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");
}

/////////////////////////////////////////////////////////////////////////////

TEST(MidSizeCarBase, Getter) {

	MidSizeCarBase const car1("VW", "Golf");
	MidSizeCarBase::UPtr const car2 = make_unique<MidSizeCarBase>("Skoda", "Fabia");

	EXPECT_EQ(car1.GetManufacturer(), "VW");
	EXPECT_EQ(car1.GetType(), "Golf");
	EXPECT_EQ(car1.GetPrice(), midSizeCarPrice);

	EXPECT_EQ(car2->GetManufacturer(), "Skoda");
	EXPECT_EQ(car2->GetType(), "Fabia");
	EXPECT_EQ(car2->GetPrice(), midSizeCarPrice);
}

TEST(MidSizeCarBase, Print) {
	ostringstream ost;

	MidSizeCarBase car1("BMW", "3er E36");
	MidSizeCarBase::UPtr const car2 = make_unique<MidSizeCarBase>("Toyota", "Prius");

	car1.Print(ost);
	EXPECT_EQ(ost.str(), "Mid-size Car: BMW 3er E36\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");

	car2->Print(ost);
	EXPECT_EQ(ost.str(), "Mid-size Car: Toyota Prius\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");
}

/////////////////////////////////////////////////////////////////////////////

TEST(PremiumCarBase, Getter) {

	PremiumCarBase const car1("Bentley", "Continental");
	PremiumCarBase::UPtr const car2 = make_unique<PremiumCarBase>("Mercedes AMG", "S-Class");

	EXPECT_EQ(car1.GetManufacturer(), "Bentley");
	EXPECT_EQ(car1.GetType(), "Continental");
	EXPECT_EQ(car1.GetPrice(), premiumCarPrice);

	EXPECT_EQ(car2->GetManufacturer(), "Mercedes AMG");
	EXPECT_EQ(car2->GetType(), "S-Class");
	EXPECT_EQ(car2->GetPrice(), premiumCarPrice);
}

TEST(PremiumCarBase, Print) {
	ostringstream ost;

	PremiumCarBase car1("Audi", "RS5");
	PremiumCarBase::UPtr const car2 = make_unique<PremiumCarBase>("Fiat", "Multipla race-spec");

	car1.Print(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Audi RS5\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");

	car2->Print(ost);
	EXPECT_EQ(ost.str(), "Premium Car: Fiat Multipla race-spec\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");
}

/////////////////////////////////////////////////////////////////////////////

TEST(SUVCarBase, Getter) {

	SUVCarBase const car1("VW", "Tiguan");
	SUVCarBase::UPtr const car2 = make_unique<SUVCarBase>("Mercedes", "G-Class");

	EXPECT_EQ(car1.GetManufacturer(), "VW");
	EXPECT_EQ(car1.GetType(), "Tiguan");
	EXPECT_EQ(car1.GetPrice(), suvCarPrice);

	EXPECT_EQ(car2->GetManufacturer(), "Mercedes");
	EXPECT_EQ(car2->GetType(), "G-Class");
	EXPECT_EQ(car2->GetPrice(), suvCarPrice);
}

TEST(SUVCarBase, Print) {
	ostringstream ost;

	SUVCarBase car1("Audi", "Q7");
	SUVCarBase::UPtr const car2 = make_unique<SUVCarBase>("BMW", "X5");

	car1.Print(ost);
	EXPECT_EQ(ost.str(), "SUV Car: Audi Q7\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");

	car2->Print(ost);
	EXPECT_EQ(ost.str(), "SUV Car: BMW X5\nThis car has the following Features:\n");
	cout << ost.str();
	ost.str("");
}

/////////////////////////////////////////////////////////////////////////////

TEST(MatrixLED, Getter) {

	try
	{
		MatrixLED const feature1{ nullptr };
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

	try
	{
		MatrixLED::UPtr const feature2 = make_unique<MatrixLED>(nullptr);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

}

/////////////////////////////////////////////////////////////////////////////

TEST(CruiseControl, Getter) {

	try
	{
		CruiseControl const feature1{ nullptr };
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

	try
	{
		CruiseControl::UPtr const feature2 = make_unique<CruiseControl>(nullptr);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

}

/////////////////////////////////////////////////////////////////////////////

TEST(Navigation, Getter) {

	try
	{
		Navigation const feature1{ nullptr };
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

	try
	{
		Navigation::UPtr const feature2 = make_unique<Navigation>(nullptr);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

}

/////////////////////////////////////////////////////////////////////////////

TEST(ACUnit, Getter) {

	try
	{
		ACUnit const feature1{ nullptr };
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

	try
	{
		ACUnit::UPtr const feature2 = make_unique<ACUnit>(nullptr);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Nullptr provided");
	}

}

/////////////////////////////////////////////////////////////////////////////