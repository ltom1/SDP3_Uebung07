#include "ACUnit.h"

std::string const ACUNit::mName = "AC Unit";

static std::string const cErrNullptr = "Feature is not connected";

ACUNit::ACUNit(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t ACUNit::GetPrice() const
{
	if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

    return mPrice + mNext->GetPrice();
}

void ACUNit::Print(std::ostream& ost) const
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
