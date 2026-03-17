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

// ---------------------------------------------------------------------------
// Intermediate abstract classes
// These exist solely to group related filters and share common parameters.
// ---------------------------------------------------------------------------

/**
 * @brief Abstract base for all blur filters (Gaussian, Box, Median).
 *
 * Stores the kernel size common to every blur type.
 * @note kernelSize must be a positive odd integer (e.g. 3, 5, 7).
 */
class BlurFilter : public Filter {
public:
    int kernelSize() const { return kernelSize_; }

protected:
    explicit BlurFilter(int kernelSize) : kernelSize_(kernelSize) {}

private:
    int kernelSize_;
};

/**
 * @brief Abstract base for all edge-detection filters
 *        (Sobel, Prewitt, Scharr, RobertsCross).
 */
class EdgeFilter : public Filter {
protected:
    EdgeFilter() = default;
};

// ---------------------------------------------------------------------------
// Concrete 2D filter declarations
// ---------------------------------------------------------------------------

/** Converts the image to greyscale. */
class GreyscaleFilter : public Filter {
public:
    void apply(Image& image) override;
    std::string name() const override { return "Greyscale"; }
};

/**
 * @brief Adjusts image brightness by an integer offset, or sets the mean
 *        pixel value to 128 when autoMode is true.
 */
class BrightnessFilter : public Filter {
public:
    /** Offset mode: clamps pixel values after adding @p offset (range -255..255). */
    explicit BrightnessFilter(int offset);

    /** Auto mode: shifts all channels so that the global mean equals 128. */
    BrightnessFilter();  // autoMode = true

    void apply(Image& image) override;
    std::string name() const override { return "Brightness"; }

private:
    int  offset_   = 0;
    bool autoMode_ = false;
};

/**
 * @brief Histogram equalisation.
 * @param colourspace "HSV" (default) or "HSL". Ignored for greyscale images.
 */
class HistogramFilter : public Filter {
public:
    explicit HistogramFilter(const std::string& colourspace = "HSV");

    void apply(Image& image) override;
    std::string name() const override { return "Histogram"; }

private:
    std::string colourspace_;
};

/**
 * @brief Gaussian blur filter.
 * @param kernelSize Positive odd integer for the kernel size.
 * @param stdev      Standard deviation of the Gaussian kernel.
 */
class GaussianBlurFilter : public BlurFilter {
public:
    GaussianBlurFilter(int kernelSize, float stdev);

    void apply(Image& image) override;
    std::string name() const override { return "GaussianBlur"; }

    float stdev() const { return stdev_; }

private:
    float stdev_;
};

/**
 * @brief Box (mean) blur filter.
 * @param kernelSize Positive odd integer for the kernel size.
 */
class BoxBlurFilter : public BlurFilter {
public:
    explicit BoxBlurFilter(int kernelSize);

    void apply(Image& image) override;
    std::string name() const override { return "BoxBlur"; }
};

/**
 * @brief Median blur filter.
 * @param kernelSize Positive odd integer for the kernel size.
 */
class MedianBlurFilter : public BlurFilter {
public:
    explicit MedianBlurFilter(int kernelSize);

    void apply(Image& image) override;
    std::string name() const override { return "MedianBlur"; }
};

/** Sobel edge-detection filter. */
class SobelFilter : public EdgeFilter {
public:
    void apply(Image& image) override;
    std::string name() const override { return "Sobel"; }
};

/** Prewitt edge-detection filter. */
class PrewittFilter : public EdgeFilter {
public:
    void apply(Image& image) override;
    std::string name() const override { return "Prewitt"; }
};

/** Scharr edge-detection filter. */
class ScharrFilter : public EdgeFilter {
public:
    void apply(Image& image) override;
    std::string name() const override { return "Scharr"; }
};

/** Roberts Cross edge-detection filter. */
class RobertsCrossFilter : public EdgeFilter {
public:
    void apply(Image& image) override;
    std::string name() const override { return "RobertsCross"; }
};

// /** Laplacian sharpening filter. */
// class SharpenFilter : public Filter {
// public:
//     void apply(Image& image) override;
//     std::string name() const override { return "Sharpen"; }
// };

// /**
//  * @brief Emboss filter.
//  * @param strength    Emboss intensity in [0, 10].
//  * @param direction   One of "NW", "NE", "SE", "SW".
//  * @param colourspace "HSV" (default) or "HSL". Ignored for greyscale images.
//  */
// class EmbossFilter : public Filter {
// public:
//     EmbossFilter(float strength,
//                  const std::string& direction,
//                  const std::string& colourspace = "HSV");

//     void apply(Image& image) override;
//     std::string name() const override { return "Emboss"; }

// private:
//     float       strength_;
//     std::string direction_;
//     std::string colourspace_;
// };

/**
 * @brief Adds salt-and-pepper noise to the image.
 * @param amount Noise density as a percentage in [0, 100].
 */
class SaltPepperFilter : public Filter {
public:
    explicit SaltPepperFilter(float amount);

    void apply(Image& image) override;
    std::string name() const override { return "SaltPepper"; }

private:
    float amount_;
};

/**
 * @brief Threshold filter: binarises the image.
 * @param threshold   Cut-off value in [0, 255].
 * @param colourspace "HSV" (default) or "HSL". Ignored for greyscale images.
 */
class ThresholdFilter : public Filter {
public:
    ThresholdFilter(int threshold,
                    const std::string& colourspace = "HSV");

    void apply(Image& image) override;
    std::string name() const override { return "Threshold"; }

private:
    int         threshold_;
    std::string colourspace_;
};

// =============================================================================
// 3D Volume Filters
// =============================================================================

/**
 * @brief Abstract base class for all 3D volume filters.
 *
 * Kept in the same file as Filter because the project spec defines a single
 * Filter.h / Filter.cpp pair. The two hierarchies are intentionally separate
 * since they operate on different data types (Image vs Volume) and volume
 * processing only requires blur before a Slice or Projection step.
 *
 * Typical usage:
 * @code
 *   std::unique_ptr<VolumeFilter> blur =
 *       std::make_unique<VolumeGaussianBlurFilter>(3, 2.0f);
 *   blur->apply(volume);
 * @endcode
 */
class VolumeFilter {
public:
    virtual ~VolumeFilter() = default;

    /**
     * @brief Apply this filter to the given volume (in-place).
     * @param volume The volume to modify.
     */
    virtual void apply(Volume& volume) = 0;

    /**
     * @brief Human-readable name of the filter.
     */
    virtual std::string name() const = 0;

    VolumeFilter(const VolumeFilter&) = delete;
    VolumeFilter& operator=(const VolumeFilter&) = delete;

protected:
    VolumeFilter() = default;
};

/**
 * @brief Abstract base for all 3D blur filters.
 *
 * Stores the kernel size shared by every volume blur type.
 * @note kernelSize must be a positive odd integer.
 */
class VolumeBlurFilter : public VolumeFilter {
public:
    int kernelSize() const { return kernelSize_; }

protected:
    explicit VolumeBlurFilter(int kernelSize) : kernelSize_(kernelSize) {}

private:
    int kernelSize_;
};

/**
 * @brief 3D Gaussian blur filter.
 *
 * Applies a separable Gaussian kernel across all three spatial axes (X, Y, Z).
 * @param kernelSize Positive odd integer for the kernel size.
 * @param stdev      Standard deviation of the Gaussian kernel.
 */
class VolumeGaussianBlurFilter : public VolumeBlurFilter {
public:
    VolumeGaussianBlurFilter(int kernelSize, float stdev);

    void apply(Volume& volume) override;
    std::string name() const override { return "VolumeGaussianBlur"; }

    float stdev() const { return stdev_; }

private:
    float stdev_;
};

/**
 * @brief 3D Median blur filter.
 *
 * Replaces each voxel with the median value of its kernelSize^3 neighbourhood.
 * @param kernelSize Positive odd integer for the kernel size.
 */
class VolumeMedianBlurFilter : public VolumeBlurFilter {
public:
    explicit VolumeMedianBlurFilter(int kernelSize);

    void apply(Volume& volume) override;
    std::string name() const override { return "VolumeMedianBlur"; }
};
