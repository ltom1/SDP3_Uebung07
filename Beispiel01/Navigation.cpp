#include "Navigation.h"

std::string const Navigation::mName = "Navigation";

Navigation::Navigation(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t Navigation::GetPrice() const
{
    return mPrice + mNext->GetPrice();
}

void Navigation::Print(std::ostream& ost) const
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
