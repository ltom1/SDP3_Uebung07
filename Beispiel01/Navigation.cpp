#include "Navigation.h"

std::string const Navigation::mName = "Navigation";

static std::string const cErrNullptr = "Feature is not connected";

Navigation::Navigation(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t Navigation::GetPrice() const
{
	if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

    return mPrice + mNext->GetPrice();
}

void Navigation::Print(std::ostream& ost) const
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
