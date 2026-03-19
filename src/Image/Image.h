// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#pragma once

#include <cstddef>      // std::size_t
#include <string>       // std::string
#include <vector>       // std::vector

/**
 * @brief Basic 2D image container used by all 2D filters.
 *
 * Responsibilities:
 *  - Own image pixel data
 *  - Store width / height / number of channels
 *  - Load PNG files from disk
 *  - Save PNG files to disk
 *  - Provide pixel access helpers for filters
 *
 * Design choice:
 *  - Filters modify an Image in-place via Filter::apply(Image&).
 *  - This class does NOT implement filter logic itself.
 *
 * Pixel storage layout:
 *  - Row-major
 *  - Interleaved channels
 *  - Example for RGB:
 *      [R,G,B, R,G,B, R,G,B, ...]
 */
class Image {
public:
    /**
     * @brief Default-construct an empty image.
     */
    Image() = default;

    /**
     * @brief Construct a blank image with the given dimensions.
     * @param width     Image width in pixels.
     * @param height    Image height in pixels.
     * @param channels  Number of channels per pixel (e.g. 1 = greyscale, 3 = RGB, 4 = RGBA).
     *
     * All pixels are initialised to 0.
     *
     * @throws std::invalid_argument if any dimension/channel count is not positive.
     */
    Image(int width, int height, int channels);

    /**
     * @brief Construct an image from already prepared pixel data.
     * @param width     Image width in pixels.
     * @param height    Image height in pixels.
     * @param channels  Number of channels per pixel.
     * @param data      Pixel buffer. Its size must equal width * height * channels.
     *
     * @throws std::invalid_argument if dimensions are invalid or data size is wrong.
     */
    Image(int width, int height, int channels, std::vector<unsigned char> data);

    // ---------------------------------------------------------------------
    // File I/O
    // ---------------------------------------------------------------------

    /**
     * @brief Load an image from a PNG file.
     * @param filename Path to the PNG file.
     * @return Loaded Image object.
     *
     * Notes:
     *  - Uses stb_image internally.
     *  - Keeps the original number of channels from the file.
     *
     * @throws std::runtime_error if loading fails.
     */
    static Image loadPNG(const std::string& filename);

    /**
     * @brief Save this image to a PNG file.
     * @param filename Output file path.
     *
     * Uses stb_image_write internally.
     *
     * @throws std::runtime_error if saving fails or the image is empty.
     */
    void savePNG(const std::string& filename) const;

    // ---------------------------------------------------------------------
    // Basic metadata
    // ---------------------------------------------------------------------

    /**
     * @brief Get image width.
     */
    int width() const noexcept { return width_; }

    /**
     * @brief Get image height.
     */
    int height() const noexcept { return height_; }

    /**
     * @brief Get number of channels per pixel.
     */
    int channels() const noexcept { return channels_; }

    /**
     * @brief True if the image has no pixel data.
     */
    bool empty() const noexcept { return data_.empty(); }

    /**
     * @brief True if the image is single-channel.
     */
    bool isGreyscale() const noexcept { return channels_ == 1; }

    /**
     * @brief Total number of bytes in the image buffer.
     */
    std::size_t size() const noexcept { return data_.size(); }

    // ---------------------------------------------------------------------
    // Raw data access
    // ---------------------------------------------------------------------

    /**
     * @brief Access raw mutable pixel buffer.
     *
     * Useful for advanced operations, but most filters should prefer at(...).
     */
    unsigned char* data() noexcept { return data_.data(); }

    /**
     * @brief Access raw read-only pixel buffer.
     */
    const unsigned char* data() const noexcept { return data_.data(); }

    // ---------------------------------------------------------------------
    // Pixel access
    // ---------------------------------------------------------------------

    /**
     * @brief Mutable access to one pixel component.
     * @param x Horizontal coordinate in [0, width-1]
     * @param y Vertical coordinate in [0, height-1]
     * @param c Channel index in [0, channels-1]
     * @return Reference to the requested component.
     *
     * @throws std::out_of_range if x, y, or c is invalid.
     */
    unsigned char& at(int x, int y, int c);

    /**
     * @brief Read-only access to one pixel component.
     * @param x Horizontal coordinate in [0, width-1]
     * @param y Vertical coordinate in [0, height-1]
     * @param c Channel index in [0, channels-1]
     * @return Const reference to the requested component.
     *
     * @throws std::out_of_range if x, y, or c is invalid.
     */
    const unsigned char& at(int x, int y, int c) const;

    /**
     * @brief Read one pixel component using "extend" boundary handling.
     *
     * This is the key helper for convolution filters.
     *
     * If (x, y) lies outside the image, coordinates are clamped to the
     * nearest valid edge pixel.
     *
     * Example:
     *  - x < 0       -> x becomes 0
     *  - x >= width  -> x becomes width-1
     *  - y < 0       -> y becomes 0
     *  - y >= height -> y becomes height-1
     *
     * This implements the project rule from the slides:
     * edge pixels are repeated as needed for the kernel size.
     *
     * @param x Horizontal coordinate (may be out of bounds)
     * @param y Vertical coordinate (may be out of bounds)
     * @param c Channel index in [0, channels-1]
     * @return Pixel component value using extend-padding logic.
     *
     * @throws std::out_of_range if c is invalid.
     * @throws std::runtime_error if the image is empty.
     */
    unsigned char getExtended(int x, int y, int c) const;

private:
    /**
     * @brief Convert (x, y, c) into a linear index into data_.
     *
     * Assumes inputs are already valid.
     */
    std::size_t index(int x, int y, int c) const;

    /**
     * @brief Validate a standard in-bounds access.
     *
     * @throws std::out_of_range if x, y, or c is invalid.
     */
    void validateCoordinates(int x, int y, int c) const;

private:
    int width_ = 0;                        ///< Image width in pixels
    int height_ = 0;                       ///< Image height in pixels
    int channels_ = 0;                     ///< Number of channels per pixel
    std::vector<unsigned char> data_;      ///< Pixel buffer
};