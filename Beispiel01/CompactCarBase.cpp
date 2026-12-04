#include "CompactCarBase.h"

std::string const CompactCarBase::mName = "Compact Car";

CompactCarBase::CompactCarBase(std::string const& manufacturer, std::string const& type) :
    CarBase(manufacturer, type)
{
}

size_t CompactCarBase::GetPrice() const
{
    return mPrice;
}

void CompactCarBase::Print(std::ostream& ost) const
{
    ost << mName << ": " << GetManufacturer() << " " << GetType() << std::endl;
    ost << "This car has the following Features:" << std::endl;
}
