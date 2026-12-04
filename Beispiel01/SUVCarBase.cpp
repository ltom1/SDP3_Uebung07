#include "SUVCarBase.h"

std::string const SUVCarBase::mName = "SUV Car";

SUVCarBase::SUVCarBase(std::string const& manufacturer, std::string const& type) :
    CarBase(manufacturer, type)
{
}

size_t SUVCarBase::GetPrice() const
{
    return mPrice;
}

void SUVCarBase::Print(std::ostream& ost) const
{
    ost << mName << ": " << GetManufacturer() << " " << GetType() << std::endl;
    ost << "This car has the following Features:" << std::endl;
}
