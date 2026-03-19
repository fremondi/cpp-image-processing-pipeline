// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#ifndef EMBOSS_FILTER_H
#define EMBOSS_FILTER_H

#include "../Filter.h"
#include "../../Image/Image.h"
#include <string>

/**
 * @brief Applies a directional emboss effect to an image.
 *
 * The filter uses a directional kernel and a strength parameter to
 * highlight edges and create a 3D-like shading effect.
 *
 * For RGB/RGBA images, processing is performed in HSV colourspace
 * (V channel only), while the alpha channel is preserved.
 */
class EmbossFilter : public Filter
{
public:

    /**
     * @brief Construct an EmbossFilter.
     * @param strength Controls emboss intensity (must be positive)
     * @param direction Kernel direction ("NW", "NE", "SE", "SW")
     * @param colourspace Colourspace for processing (default: "HSV")
     */
    EmbossFilter(float strength,
                 const std::string& direction,
                 const std::string& colourspace = "HSV");

    /**
     * @brief Apply emboss filter to the image (in-place).
     */
    void apply(Image& image) override;

    /**
     * @brief Get filter name.
     */
    std::string name() const override
    {
        return "Emboss";
    }

private:

    float       strength_;      ///< Emboss intensity
    std::string direction_;     ///< Kernel direction
    std::string colourspace_;   ///< Processing mode (e.g. HSV)

};

#endif