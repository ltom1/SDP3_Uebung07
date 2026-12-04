#include "CarBase.h"

CarBase::CarBase(std::string const& manufacturer, std::string const& type) :
	mManufacturer{ manufacturer },
	mType{ type }
{}

std::string_view CarBase::GetManufacturer() const
{
	return mManufacturer;
}

std::string_view CarBase::GetType() const
{
	return mType;
}