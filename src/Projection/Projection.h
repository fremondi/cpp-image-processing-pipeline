// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include <utility>

#include "../Image/Image.h"
#include "../Volume/Volume.h"

/**
 * @brief Base class for z-axis volume projections.
 *
 * A projection collapses each voxel column (x, y, z) into a single output
 * pixel by combining values across an inclusive z-range. If both slab bounds
 * are left at their default value of -1, the full depth of the volume is used.
 */
class Projection {
public:
    Projection() = default;
    Projection(int zStart, int zEnd);
    virtual ~Projection() = default;

    virtual Image apply(const Volume& volume) const = 0;

protected:
    /**
     * @brief Resolve the effective inclusive slab bounds for this projection.
     *
     * The full volume is selected when no explicit slab was configured.
     * Partially specified slabs are rejected to avoid ambiguous defaults.
     *
     * @throws std::invalid_argument if the volume is empty.
     * @throws std::out_of_range if the configured slab is invalid.
     */
    std::pair<int, int> slabBounds(const Volume& volume) const;

private:
    // A value of -1 on both bounds means "project the whole volume".
    int zStart_ = -1;
    int zEnd_ = -1;
};
