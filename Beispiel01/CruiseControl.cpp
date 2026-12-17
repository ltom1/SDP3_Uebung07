#include "CruiseControl.h"
std::string const CruiseControl::mName = "Cruise control";

CruiseControl::CruiseControl(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t CruiseControl::GetPrice() const
{
    return mPrice + mNext->GetPrice();
}

void CruiseControl::Print(std::ostream& ost) const
{
	mFeatureCounter++;
	mNext->Print(ost);

	ost << mName;
	if (mFeatureCounter > 1)
	{
		ost << ", ";
	}
	else
	{
		ost << std::endl << std::endl;
	}
	mFeatureCounter--;

}
