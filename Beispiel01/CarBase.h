#ifndef CARBASE_H
#define CARBASE_H

#include "Object.h"
#include "ICarComponent.h"

#include <string>

/// @author Philip Ackermann
/// @date 03.12.2026
/// @brief Abstract class for basetypes of cars
class CarBase : public ICarComponent, public Object
{
public:
	/// @returns The manufacturer brand
	std::string_view GetManufacturer() const override;

	/// @returns The manufacturer's type
	std::string_view GetType() const override;

protected:
	/// @brief CTor
	/// @param[in] manufacturer The manufacturer brand
	/// @param[in] type The manufacturer's type
	CarBase(std::string const& manufacturer, std::string const& type);

private:
	/// @brief The manufacturer brand
	std::string const mManufacturer;

	/// @brief The manufacturer's type
	std::string const mType;

};

#endif