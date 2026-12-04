#include "Feature.h"

// initialize conter for features
size_t Feature::mFeatureCounter = 0;

static std::string const cErrNullptr = "Feature is not connected";

Feature::Feature(ICarComponent::UPtr next) :
    mNext(std::move(next))
{}

std::string_view Feature::GetManufacturer() const
{
    if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

    return mNext->GetManufacturer();
}

std::string_view Feature::GetType() const
{
    if (mNext == nullptr) throw std::invalid_argument(cErrNullptr);

    return mNext->GetType();
}
