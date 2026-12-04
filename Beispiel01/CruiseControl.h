#ifndef CRUISECONTROL_H
#define CRUISECONTROL_H

#include "Feature.h"

/// @author Philip Ackermann
/// @date 03.12.2026
/// @brief a car feature
class CruiseControl : public Feature
{
public:
	/// @brief CTor
	/// @praram[in] next The next connected Feature or CarBase
	CruiseControl(ICarComponent::UPtr next);

	/// @brief Gets the total price for this car
	/// @returns The price of this component and all subcomponents
	size_t GetPrice() const override;

	/// @brief Prints all information about a car
	/// @param[inout] ost The std::ostream to print the data to
	void Print(std::ostream& ost) const override;

private:
	/// @brief String for print output of the Feature
	static std::string const mName;

	/// @brief Surcharge for Cruise control
	static size_t const mPrice = 74;

};

#endif