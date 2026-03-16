#pragma once

#include <vector>

/**
 * @brief Utility class for finding the median of a collection of values.
 * * This class implements a custom QuickSelect algorithm to find the median,
 * strictly adhering to the constraint that no standard library sorting functions
 * (like std::sort or std::nth_element) may be used.
 */
class Median {
public:
    /**
     * @brief Finds the median value in the given array.
     * * @param values A vector of unsigned char (pixel intensities). 
     * Note: This vector will be modified (partially sorted) in-place.
     * @return unsigned char The median value.
     */
    static unsigned char findMedian(std::vector<unsigned char>& values);

private:
    // Prevent instantiation
    Median() = default;

    /**
     * @brief Helper function for QuickSelect. Partitions the array around a pivot.
     */
    static int partition(std::vector<unsigned char>& arr, int left, int right);

    /**
     * @brief Recursive QuickSelect function to find the k-th smallest element.
     */
    static unsigned char quickSelect(std::vector<unsigned char>& arr, int left, int right, int k);
    
    /**
     * @brief Manual swap function to avoid any implicit reliance on STL algorithms.
     */
    static void swap(unsigned char& a, unsigned char& b);
};