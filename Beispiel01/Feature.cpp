#include "Feature.h"

// initialize conter for features
size_t Feature::mFeatureCounter = 0;

static std::string const cErrNullptr = "Nullptr provided";

Feature::Feature(ICarComponent::UPtr next) :
    mNext(std::move(next))
{
    if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);
}

std::string_view Feature::GetManufacturer() const
{
    return mNext->GetManufacturer();
}

std::string_view Feature::GetType() const
{
    return mNext->GetType();
}
