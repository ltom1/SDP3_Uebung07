#include "PremiumCarBase.h"

std::string const PremiumCarBase::mName = "Premium Car";

PremiumCarBase::PremiumCarBase(std::string const& manufacturer, std::string const& type) :
    CarBase(manufacturer, type)
{
}

size_t PremiumCarBase::GetPrice() const
{
    return mPrice;
}

void PremiumCarBase::Print(std::ostream& ost) const
{
    ost << mName << ": " << GetManufacturer() << " " << GetType() << std::endl;
    ost << "This car has the following Features:" << std::endl;
}
