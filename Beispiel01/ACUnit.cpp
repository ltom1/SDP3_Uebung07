#include "ACUnit.h"

std::string const ACUNit::mName = "AC Unit";

ACUNit::ACUNit(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t ACUNit::GetPrice() const
{
    return mPrice + mNext->GetPrice();
}

void ACUNit::Print(std::ostream& ost) const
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
