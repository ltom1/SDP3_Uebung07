#include "MatrixLED.h"

std::string const MatrixLED::mName = "Matrix LED";

static std::string const cErrNullptr = "Feature is not connected";

MatrixLED::MatrixLED(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t MatrixLED::GetPrice() const
{
	if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

	return mPrice + mNext->GetPrice();
}

void MatrixLED::Print(std::ostream& ost) const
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
