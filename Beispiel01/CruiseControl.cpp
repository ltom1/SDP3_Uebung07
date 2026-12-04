#include "CruiseControl.h"
std::string const CruiseControl::mName = "Cruise control";

static std::string const cErrNullptr = "Feature is not connected";

CruiseControl::CruiseControl(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t CruiseControl::GetPrice() const
{
	if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

    return mPrice + mNext->GetPrice();
}

void CruiseControl::Print(std::ostream& ost) const
{
	if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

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
