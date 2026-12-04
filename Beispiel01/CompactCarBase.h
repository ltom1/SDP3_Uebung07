#ifndef COMPACTCARBASE_H
#define COMPACTCARBASE_H

#include "CarBase.h"

/// @author Philip Ackermann
/// @date 03.12.2026
/// @brief a car base
class CompactCarBase : public CarBase
{
public:
	/// @brief std::unique_ptr of this class
	using UPtr = std::unique_ptr<CompactCarBase>;

	/// @brief CTor
	/// @param[in] manufacturer The manufacturer brand
	/// @param[in] type The manufacturer's type
	CompactCarBase(std::string const& manufacturer, std::string const& type);

	/// @brief Gets the total price for this car
	/// @returns The price of this component and all subcomponents
	size_t GetPrice() const override;

	/// @brief Prints all information about a car
	/// @param[inout] ost The std::ostream to print the data to
	void Print(std::ostream& ost) const override;

private:
	/// @brief String for print output of car base type
	static std::string const mName;

	/// @brief Price for a Compact Car
	static size_t const mPrice = 1639;

};

#endif