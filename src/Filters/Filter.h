#pragma once

#include <string>

// Forward declarations - concrete subclasses must include "Image.h" / "Volume.h" in their .cpp
class Image;
class Volume;

/**
 * @brief Abstract base class for all 2D image filters.
 *
 * All filters operate on an Image in-place via apply(Image&).
 * Subclasses receive their parameters through their own constructors.
 *
 * Typical usage (filter chaining):
 * @code
 *   std::vector<std::unique_ptr<Filter>> pipeline;
 *   pipeline.push_back(std::make_unique<GreyscaleFilter>());
 *   pipeline.push_back(std::make_unique<GaussianBlurFilter>(5, 2.0f));
 *   for (auto& f : pipeline) f->apply(image);
 * @endcode
 */
class Filter {
public:
    virtual ~Filter() = default;

    /**
     * @brief Apply this filter to the given image (in-place).
     * @param image The image to modify.
     */
    virtual void apply(Image& image) = 0;

    /**
     * @brief Human-readable name of the filter (for logging / error messages).
     */
    virtual std::string name() const = 0;

    // Filters are stateless value objects - no copying or moving needed.
    Filter(const Filter&) = delete;
    Filter& operator=(const Filter&) = delete;

protected:
    Filter() = default;
};
