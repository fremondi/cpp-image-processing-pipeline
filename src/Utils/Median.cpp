#include "Median.h"

void Median::swap(unsigned char& a, unsigned char& b) {
    unsigned char temp = a;
    a = b;
    b = temp;
}

int Median::partition(std::vector<unsigned char>& arr, int left, int right) {
    // We choose the rightmost element as the pivot
    unsigned char pivot = arr[right];
    int i = left;
    
    for (int j = left; j < right; ++j) {
        if (arr[j] <= pivot) {
            swap(arr[i], arr[j]);
            i++;
        }
    }
    // Place the pivot in its correct sorted position
    swap(arr[i], arr[right]);
    return i;
}

unsigned char Median::quickSelect(std::vector<unsigned char>& arr, int left, int right, int k) {
    // Base case: If the array contains only one element, return it
    if (left == right) {
        return arr[left];
    }

    // Partition the array and get the pivot index
    int pivotIndex = partition(arr, left, right);

    // If the pivot is exactly at the k-th position, we found our median
    if (k == pivotIndex) {
        return arr[k];
    } 
    // If k is less than the pivot index, the median must be in the left sub-array
    else if (k < pivotIndex) {
        return quickSelect(arr, left, pivotIndex - 1, k);
    } 
    // Otherwise, it must be in the right sub-array
    else {
        return quickSelect(arr, pivotIndex + 1, right, k);
    }
}

unsigned char Median::findMedian(std::vector<unsigned char>& values) {
    if (values.empty()) {
        return 0; 
    }
    
    int n = values.size();
    // The median is the element at index n / 2 in a sorted array.
    // quickSelect will partially sort the array just enough to find this element.
    return quickSelect(values, 0, n - 1, n / 2);
}