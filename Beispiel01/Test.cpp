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

	MatrixLED const feature1{nullptr};
	MatrixLED::UPtr const feature2 = make_unique<MatrixLED>(nullptr);


	try
	{
		size_t price = feature1.GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		size_t price = feature2->GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}
	
}

TEST(MatrixLED, Print) {
	ostringstream ost;

	MatrixLED const feature1{ nullptr };
	MatrixLED::UPtr const feature2 = make_unique<MatrixLED>(nullptr);

	try
	{
		feature1.Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		feature2->Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}

/////////////////////////////////////////////////////////////////////////////

TEST(CruiseControl, Getter) {

	CruiseControl const feature1{ nullptr };
	CruiseControl::UPtr const feature2 = make_unique<CruiseControl>(nullptr);


	try
	{
		size_t price = feature1.GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		size_t price = feature2->GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}

TEST(CruiseControl, Print) {
	ostringstream ost;

	CruiseControl const feature1{ nullptr };
	CruiseControl::UPtr const feature2 = make_unique<CruiseControl>(nullptr);

	try
	{
		feature1.Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		feature2->Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}

/////////////////////////////////////////////////////////////////////////////

TEST(Navigation, Getter) {

	Navigation const feature1{ nullptr };
	Navigation::UPtr const feature2 = make_unique<Navigation>(nullptr);


	try
	{
		size_t price = feature1.GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		size_t price = feature2->GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}

TEST(Navigation, Print) {
	ostringstream ost;

	Navigation const feature1{ nullptr };
	Navigation::UPtr const feature2 = make_unique<Navigation>(nullptr);

	try
	{
		feature1.Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		feature2->Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}

/////////////////////////////////////////////////////////////////////////////

TEST(ACUNit, Getter) {

	ACUNit const feature1{ nullptr };
	ACUNit::UPtr const feature2 = make_unique<ACUNit>(nullptr);


	try
	{
		size_t price = feature1.GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		size_t price = feature2->GetPrice();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetManufacturer();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature1.GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		string_view name = feature2->GetType();
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}

TEST(ACUNit, Print) {
	ostringstream ost;

	ACUNit const feature1{ nullptr };
	ACUNit::UPtr const feature2 = make_unique<ACUNit>(nullptr);

	try
	{
		feature1.Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

	try
	{
		feature2->Print(ost);
		FAIL();
	}
	catch (invalid_argument const& ex)
	{
		EXPECT_STREQ(ex.what(), "Feature is not connected");
	}

}