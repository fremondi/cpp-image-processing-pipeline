# Volume Module

This folder contains the `Volume` class used for **3D volume processing**.

A volume represents a stack of 2D images and is built on top of the `Image` class.

---

## Responsibilities

The `Volume` class is responsible for:

- storing a stack of image slices
- storing volume dimensions (width, height, depth)
- providing access to slices and voxels
- extracting slices in different planes (x-z and y-z)
- supporting operations on subsets of slices (slabs)

It is **not responsible for** applying filters or handling program input/output logic.

---

## Internal representation

A volume is stored as a vector of `Image` objects:
std::vector<Image> slices_


Each image corresponds to one **z-slice** of the dataset.

Coordinate system:

- **x** → horizontal coordinate
- **y** → vertical coordinate
- **z** → slice index

All slices must have the same width, height, and number of channels.

---

## Constructors

### `Volume()`

Creates an empty volume.

Example:

```cpp
Volume vol;


Volume(std::vector<Image> slices)
Creates a volume from a stack of images.
std::vector<Image> slices;
Volume vol(slices);

