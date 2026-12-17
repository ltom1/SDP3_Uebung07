#include "MatrixLED.h"

std::string const MatrixLED::mName = "Matrix LED";

MatrixLED::MatrixLED(ICarComponent::UPtr next) :
	Feature(std::move(next))
{}

size_t MatrixLED::GetPrice() const
{
	return mPrice + mNext->GetPrice();
}

void MatrixLED::Print(std::ostream& ost) const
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
