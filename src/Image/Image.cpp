// Team Euler

// Roy Wang ada-rw1225
// Haoquan Chen ada-hc725
// Camille Davoine ada-cd1725
// Mingda Santos ada-ms3325
// Zihua Zhang ada-zz1325
// Tianyi Xiao ada-tx425
// Francesco Remondi ada-fgr25

#include "Image.h"

#include <algorithm>    // std::clamp
#include <stdexcept>    // std::invalid_argument, std::runtime_error, std::out_of_range
#include <utility>      // std::move

// -----------------------------------------------------------------------------
// stb_image / stb_image_write implementation
// -----------------------------------------------------------------------------

#include "stb_image.h"
#include "stb_image_write.h"

// -----------------------------------------------------------------------------
// Constructors
// -----------------------------------------------------------------------------

Image::Image(int width, int height, int channels)
    : width_(width),
      height_(height),
      channels_(channels),
      data_(static_cast<std::size_t>(width) * height * channels, 0) {

    // Validate dimensions and channel count.
    if (width <= 0 || height <= 0 || channels <= 0) {
        throw std::invalid_argument(
            "Image(width, height, channels): all values must be positive."
        );
    }
}

Image::Image(int width, int height, int channels, std::vector<unsigned char> data)
    : width_(width),
      height_(height),
      channels_(channels),
      data_(std::move(data)) {

    // Basic argument validation.
    if (width <= 0 || height <= 0 || channels <= 0) {
        throw std::invalid_argument(
            "Image(width, height, channels, data): all values must be positive."
        );
    }

    // Check that the caller supplied exactly the right number of bytes.
    const std::size_t expectedSize =
        static_cast<std::size_t>(width_) * height_ * channels_;

    if (data_.size() != expectedSize) {
        throw std::invalid_argument(
            "Image(width, height, channels, data): data size does not match dimensions."
        );
    }
}

// -----------------------------------------------------------------------------
// File I/O
// -----------------------------------------------------------------------------

Image Image::loadPNG(const std::string& filename) {
    int width = 0;
    int height = 0;
    int channels = 0;

    // stbi_load allocates a raw pixel buffer.
    // The last argument = 0 means: keep the original channel count from file.
    unsigned char* raw =
        stbi_load(filename.c_str(), &width, &height, &channels, 0);

    if (!raw) {
        throw std::runtime_error("Failed to load image: " + filename);
    }

    // Copy stb's raw data into a std::vector so memory ownership is automatic.
    const std::size_t numBytes =
        static_cast<std::size_t>(width) * height * channels;

    std::vector<unsigned char> buffer(raw, raw + numBytes);

    // Free the memory allocated by stb_image.
    stbi_image_free(raw);

    // Return a fully owned Image object.
    return Image(width, height, channels, std::move(buffer));
}

void Image::savePNG(const std::string& filename) const {
    if (empty()) {
        throw std::runtime_error("Cannot save an empty image.");
    }

    // For PNG writing, stride = number of bytes in one row.
    const int strideInBytes = width_ * channels_;

    const int success = stbi_write_png(
        filename.c_str(),      // output path
        width_,                // image width
        height_,               // image height
        channels_,             // channels per pixel
        data_.data(),          // raw pixel buffer
        strideInBytes          // row stride in bytes
    );

    if (success == 0) {
        throw std::runtime_error("Failed to save image: " + filename);
    }
}

// -----------------------------------------------------------------------------
// Private helpers
// -----------------------------------------------------------------------------

std::size_t Image::index(int x, int y, int c) const {
    // Row-major layout with interleaved channels:
    // pixelIndex = (y * width + x)
    // final byte = pixelIndex * channels + c
    return (static_cast<std::size_t>(y) * width_ + x) * channels_ + c;
}

void Image::validateCoordinates(int x, int y, int c) const {
    if (x < 0 || x >= width_) {
        throw std::out_of_range("Image x coordinate out of range.");
    }
    if (y < 0 || y >= height_) {
        throw std::out_of_range("Image y coordinate out of range.");
    }
    if (c < 0 || c >= channels_) {
        throw std::out_of_range("Image channel index out of range.");
    }
}

// -----------------------------------------------------------------------------
// Standard pixel access
// -----------------------------------------------------------------------------

unsigned char& Image::at(int x, int y, int c) {
    validateCoordinates(x, y, c);
    return data_[index(x, y, c)];
}

const unsigned char& Image::at(int x, int y, int c) const {
    validateCoordinates(x, y, c);
    return data_[index(x, y, c)];
}

// -----------------------------------------------------------------------------
// Extend-padding access
// -----------------------------------------------------------------------------

unsigned char Image::getExtended(int x, int y, int c) const {
    if (empty()) {
        throw std::runtime_error("Cannot access pixels from an empty image.");
    }

    if (c < 0 || c >= channels_) {
        throw std::out_of_range("Image channel index out of range.");
    }

    // "Extend" boundary handling:
    // clamp out-of-range coordinates to the nearest legal edge coordinate.
    //
    // Example for width = 5:
    //   x = -2 -> 0
    //   x = -1 -> 0
    //   x =  0 -> 0
    //   x =  4 -> 4
    //   x =  5 -> 4
    //   x =  8 -> 4
    //
    // Same idea for y.
    const int clampedX = std::clamp(x, 0, width_ - 1);
    const int clampedY = std::clamp(y, 0, height_ - 1);

    return data_[index(clampedX, clampedY, c)];
}