# Image Module

This folder contains the `Image` class used for all 2D image processing.

The goal of the class is to give every filter implementation the same shared image representation, so people do not need to deal directly with raw `stb_image` pointers in their filter code.

---

# What this class is responsible for

The `Image` class is responsible for:

- storing pixel data
- storing image width, height, and number of channels
- loading PNG files from disk
- saving PNG files to disk
- giving safe access to pixels
- supporting **extend boundary handling** for convolution filters

The class is **not** responsible for:

- applying filters
- parsing command-line arguments
- deciding which filter to run
- handling volume data

Those responsibilities belong elsewhere in the project.

---

# Internal representation

Pixels are stored in a single `std::vector<unsigned char>` buffer.

The storage layout is:

- row-major
- interleaved channels

For example, for an RGB image, the data is laid out like this:

```
[R,G,B, R,G,B, R,G,B, ...]
```

So a pixel at position `(x, y)` with channel `c` is accessed by converting `(x, y, c)` into a single index.

---

# Available functions

Below is a complete overview of the functions available in the `Image` class.

---

## Constructors

### `Image()`

Creates an empty image.

Use this only if you want to declare an `Image` object first and fill it later.

Example:

```cpp
Image img;
```

---

### `Image(int width, int height, int channels)`

Creates a blank image with the given dimensions and channel count.

All pixel values are initialised to `0`.

#### Parameters

- `width` = image width in pixels
- `height` = image height in pixels
- `channels` = number of channels per pixel

Typical channel counts:

- `1` = greyscale
- `3` = RGB
- `4` = RGBA

Example:

```cpp
Image img(512, 512, 3);
```

This creates a black 512×512 RGB image.

---

### `Image(int width, int height, int channels, std::vector<unsigned char> data)`

Creates an image using an already prepared pixel buffer.

This is mainly useful internally when loading an image from file, but it can also be used manually.

#### Parameters

- `width` = image width
- `height` = image height
- `channels` = number of channels
- `data` = raw pixel buffer

Important requirement:

```
data.size() == width * height * channels
```

Example:

```cpp
std::vector<unsigned char> data(100 * 100 * 3, 255);
Image img(100, 100, 3, data);
```

This creates a 100×100 white RGB image.

---

# File I/O functions

These functions use the libraries:

- `stb_image.h`
- `stb_image_write.h`

These libraries are already provided with the project.

---

## `static Image loadPNG(const std::string& filename)`

Loads a PNG image from disk and returns it as an `Image`.

#### Parameters

- `filename` = path to the PNG file

Example:

```cpp
Image img = Image::loadPNG("input.png");
```

Notes:

- The number of channels is preserved from the file.
- Internally uses `stbi_load()`.

---

## `void savePNG(const std::string& filename) const`

Saves the current image to a PNG file.

#### Parameters

- `filename` = output file path

Example:

```cpp
img.savePNG("output.png");
```

Internally this calls:

```
stbi_write_png(...)
```

---

# Metadata functions

These functions return basic information about the image.

---

## `int width() const`

Returns the image width in pixels.

Example:

```cpp
int w = img.width();
```

---

## `int height() const`

Returns the image height in pixels.

Example:

```cpp
int h = img.height();
```

---

## `int channels() const`

Returns the number of channels per pixel.

Example:

```cpp
int c = img.channels();
```

Typical values:

- 1 = greyscale
- 3 = RGB
- 4 = RGBA

---

## `bool empty() const`

Returns `true` if the image contains no pixel data.

Example:

```cpp
if (img.empty()) {
    // image not loaded
}
```

---

## `bool isGreyscale() const`

Returns `true` if the image has exactly one channel.

Example:

```cpp
if (img.isGreyscale()) {
    // treat as greyscale image
}
```

---

## `std::size_t size() const`

Returns the total number of bytes stored in the pixel buffer.

Example:

```cpp
std::size_t bytes = img.size();
```

This is usually:

```
width * height * channels
```

---

# Raw data access

These functions expose the internal pixel buffer.

Most filters **do not need these**.

---

## `unsigned char* data()`

Returns a mutable pointer to the pixel buffer.

Example:

```cpp
unsigned char* ptr = img.data();
```

---

## `const unsigned char* data() const`

Returns a read-only pointer to the pixel buffer.

Example:

```cpp
const unsigned char* ptr = img.data();
```

---

# Pixel access functions

These are the most commonly used functions when implementing filters.

---

## `unsigned char& at(int x, int y, int c)`

Returns a reference to a pixel component.

This allows both reading and writing.

#### Parameters

- `x` = horizontal coordinate
- `y` = vertical coordinate
- `c` = channel index

Example:

```cpp
unsigned char red = img.at(10, 20, 0);
img.at(10, 20, 0) = 255;
```

For an RGB image:

- channel `0` = red
- channel `1` = green
- channel `2` = blue

For greyscale images:

- channel `0` = intensity

Important:

`at()` assumes the coordinates are valid.

For convolution filters where coordinates may fall outside the image, use `getExtended()` instead.

---

## `const unsigned char& at(int x, int y, int c) const`

Const version of `at()`.

Used when the image should not be modified.

Example:

```cpp
unsigned char value = img.at(5, 5, 0);
```

---

# Boundary handling

This project requires **extend padding** when using convolution filters.

---

## `unsigned char getExtended(int x, int y, int c) const`

Returns a pixel value using **extend boundary handling**.

If `(x, y)` lies outside the image, the nearest edge pixel is used.

Example image:

```
a b c
d e f
g h i
```

With extend padding it behaves like this:

```
a a b c c
a a b c c
d d e f f
g g h i i
g g h i i
```

Examples:

- `(-1,0)` behaves like `(0,0)`
- `(3,0)` behaves like `(2,0)`
- `(0,-1)` behaves like `(0,0)`
- `(2,5)` behaves like `(2,2)`

This is necessary when applying convolution kernels at image borders.

---

# Typical usage

---

## Load an image

```cpp
Image img = Image::loadPNG("input.png");
```

---

## Get image size

```cpp
int w = img.width();
int h = img.height();
int c = img.channels();
```

---

## Read and write pixels

```cpp
unsigned char r = img.at(10, 20, 0);
img.at(10, 20, 0) = 255;
```

---

## Save the result

```cpp
img.savePNG("output.png");
```

---

# Example filter-style loop

```cpp
for (int y = 0; y < img.height(); ++y) {
    for (int x = 0; x < img.width(); ++x) {

        unsigned char r = img.at(x, y, 0);
        unsigned char g = img.at(x, y, 1);
        unsigned char b = img.at(x, y, 2);

        unsigned char grey = (r + g + b) / 3;

        img.at(x, y, 0) = grey;
        img.at(x, y, 1) = grey;
        img.at(x, y, 2) = grey;
    }
}
```

---

# Example convolution usage

```cpp
for (int ky = -1; ky <= 1; ++ky) {
    for (int kx = -1; kx <= 1; ++kx) {

        unsigned char p = img.getExtended(x + kx, y + ky, channel);

        // apply kernel weight to p
    }
}
```

---

# Which function should I use?

General rule:

- use `loadPNG()` and `savePNG()` for file I/O
- use `width()`, `height()`, `channels()` for metadata
- use `at()` for normal pixel access
- use `getExtended()` when reading neighbours for convolution
- avoid raw `data()` unless necessary

---

# Advice for filter implementers

When writing filters:

- use `getExtended()` when reading neighbouring pixels
- use `at()` when writing the final output pixel
- do not call `stbi_load()` or `stbi_write_png()` directly
- do not modify image dimensions
- keep filter logic inside filter classes

This keeps the project structure consistent and easier to maintain.

---

# Minimal working example

```cpp
#include "Image.h"

int main() {

    Image img = Image::loadPNG("input.png");

    for (int ch = 0; ch < img.channels(); ++ch) {
        img.at(0, 0, ch) = 255;
    }

    img.savePNG("output.png");

    return 0;
}
```

---

# Summary

The `Image` class provides everything required for 2D filter implementations:

- constructors
- PNG loading
- PNG saving
- metadata access
- pixel access
- extend-padding for convolution filters

If everyone uses this API consistently, filters will be easier to implement and debug.