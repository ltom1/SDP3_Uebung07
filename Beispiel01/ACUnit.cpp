#include "ACUnit.h"

std::string const ACUnit::mName = "AC Unit";

ACUnit::ACUnit(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t ACUnit::GetPrice() const
{
    return mPrice + mNext->GetPrice();
}

void ACUnit::Print(std::ostream& ost) const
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
