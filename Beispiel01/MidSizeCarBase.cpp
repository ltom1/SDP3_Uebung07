#include "MidSizeCarBase.h"

std::string const MidSizeCarBase::mName = "Mid-size Car";

MidSizeCarBase::MidSizeCarBase(std::string const& manufacturer, std::string const& type) :
    CarBase(manufacturer, type)
{
}

size_t MidSizeCarBase::GetPrice() const
{
    return mPrice;
}

void MidSizeCarBase::Print(std::ostream& ost) const
{
    ost << mName << ": " << GetManufacturer() << " " << GetType() << std::endl;
    ost << "This car has the following Features:" << std::endl;
}
