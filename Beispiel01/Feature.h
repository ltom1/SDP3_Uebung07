#ifndef FEATURE_H
#define FEATURE_H

#include "Object.h"
#include "ICarComponent.h"

#include <string>

/// @author Philip Ackermann
/// @date 03.12.2026
/// @brief Abstract class for car features
class Feature : public ICarComponent, public Object
{
public:
	/// @brief CTor
	/// @praram[in] next The next connected Feature or CarBase
	Feature(ICarComponent::UPtr next);

	/// @returns The manufacturer brand
	///
	/// Gets the manufacturer Brand from the CarBase attached
	/// at the end of the Feature Chain
	std::string_view GetManufacturer() const override;

	/// @returns The manufacturer's type
	///
	/// Gets the manufacturer's type from the CarBase attached
	/// at the end of the Feature Chain
	std::string_view GetType() const override;

protected:

	/// @brief Pointer to next elemet
	///
	/// can be another Feature or the CarBase
	ICarComponent::UPtr mNext;

	/// @brief counter for features
	static size_t mFeatureCounter;

};



#endif