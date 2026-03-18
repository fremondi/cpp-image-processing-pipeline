#pragma once

#include "../Projection.h"

/**
 * @brief Median-intensity projection over a volume slab.
 */
class MedianAIPProjection : public Projection {
public:
    using Projection::Projection;

    Image apply(const Volume& volume) const override;
};
