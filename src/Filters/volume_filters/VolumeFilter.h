#pragma once

#include <string>

// Forward declaration - concrete volume filters must include "Volume.h" in their .cpp files
class Volume;

/**
 * @brief Abstract base class for all 3D volume filters.
 *
 * All volume filters operate on a Volume in-place via apply(Volume&).
 * Subclasses receive their specific parameters through their own constructors.
 *
 * Typical usage (filter chaining):
 * @code
 * std::vector<std::unique_ptr<VolumeFilter>> pipeline;
 * pipeline.push_back(std::make_unique<MedianBlur3D>(3));
 * for (auto& f : pipeline) f->apply(volume);
 * @endcode
 */
class VolumeFilter {
public:
    virtual ~VolumeFilter() = default;

    /**
     * @brief Apply this filter to the given 3D volume (in-place).
     * @param volume The volume dataset to modify.
     */
    virtual void apply(Volume& volume) = 0;

    /**
     * @brief Human-readable name of the filter (for logging / error messages).
     */
    virtual std::string name() const = 0;

    // Filters are stateless value objects - no copying or moving needed.
    VolumeFilter(const VolumeFilter&) = delete;
    VolumeFilter& operator=(const VolumeFilter&) = delete;

protected:
    VolumeFilter() = default;
};