#ifndef ALGO_H
#define ALGO_H

// Sorting
void bubbleSort(int arr[], int n);
void selectionSort(int arr[], int n);
void insertionSort(int arr[], int n);
void mergeSort(int arr[], int l, int r);
void quickSort(int arr[], int low, int high);

// Searching
int binarySearch(int arr[], int n, int key);
int lowerBound(int arr[], int n, int key);
int upperBound(int arr[], int n, int key);

#endif