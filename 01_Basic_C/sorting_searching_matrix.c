/*
 * ===========================================================================
 * File        : sorting_searching.c
 * Description : Essential sorting and searching algorithms for embedded systems.
 *               Covers Bubble Sort, Selection Sort, Insertion Sort, Binary Search,
 *               and Linear Search. These are critical for:
 *               - RTOS task priority sorting
 *               - DTC (Diagnostic Trouble Code) lookup tables
 *               - Sensor data filtering and ordering
 *
 * Author      : Embedded C Interview Prep
 * Standard    : ANSI C99
 * Compiler    : GCC
 *
 * Algorithms Covered:
 *   Sort           | Time (Best) | Time (Avg) | Time (Worst) | Space
 *   Bubble Sort    | O(n)        | O(n²)      | O(n²)        | O(1)
 *   Selection Sort | O(n²)       | O(n²)      | O(n²)        | O(1)
 *   Insertion Sort | O(n)        | O(n²)      | O(n²)        | O(1)
 *
 *   Search         | Time (Best) | Time (Avg) | Time (Worst) | Space
 *   Linear Search  | O(1)        | O(n)       | O(n)         | O(1)
 *   Binary Search  | O(1)        | O(log n)   | O(log n)     | O(1)
 *
 * Embedded Note:
 *   Insertion Sort is best for nearly-sorted small arrays (sensor readings).
 *   Binary Search requires sorted array — used in DTC lookup tables in AUTOSAR.
 *   All algorithms are in-place (O(1) space) — critical for RAM-limited MCUs.
 * ===========================================================================
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>  /* memcpy */

#define ARRAY_SIZE(arr)  (sizeof(arr) / sizeof((arr)[0]))
#define NOT_FOUND        (-1)

/* =========================================================================
 * UTILITY FUNCTIONS
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: swap
 * Description: Swaps two integers in-place using XOR (no temp variable).
 *              XOR swap is register-efficient but avoid if a == b (same variable)!
 * ------------------------------------------------------------------------- */
static void swap(int32_t *a, int32_t *b)
{
    /* Standard swap with temp — safest approach, compiler optimizes well */
    int32_t temp = *a;
    *a = *b;
    *b = temp;
}

/* -------------------------------------------------------------------------
 * Function: print_array
 * Description: Prints an integer array — useful for debugging in embedded.
 *              In embedded, this maps to UART printf output.
 * ------------------------------------------------------------------------- */
static void print_array(const int32_t *arr, uint8_t size, const char *label)
{
    printf("%s: [", label);
    for (uint8_t i = 0U; i < size; i++)
    {
        printf("%d", arr[i]);
        if (i < (size - 1U)) printf(", ");
    }
    printf("]\n");
}

/* =========================================================================
 * SECTION 1: SORTING ALGORITHMS
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: bubble_sort
 * Description: Repeatedly swaps adjacent elements if out of order.
 *              Optimized: stops early if no swaps in a pass (already sorted).
 *              Best case O(n) — already sorted array.
 * Parameters : arr  - pointer to array to sort
 *              size - number of elements
 * ------------------------------------------------------------------------- */
void bubble_sort(int32_t *arr, uint8_t size)
{
    uint8_t swapped;

    for (uint8_t pass = 0U; pass < (size - 1U); pass++)
    {
        swapped = 0U;  /* Optimization flag */

        for (uint8_t j = 0U; j < (size - pass - 1U); j++)
        {
            if (arr[j] > arr[j+1])
            {
                swap(&arr[j], &arr[j+1]);
                swapped = 1U;
            }
        }

        /* If no swap occurred, array is already sorted — early exit */
        if (swapped == 0U)
        {
            break;
        }
    }
}

/* -------------------------------------------------------------------------
 * Function: selection_sort
 * Description: Finds minimum element and places it at correct position.
 *              Always O(n²) — good when write operations are expensive
 *              (e.g., sorting in EEPROM where write cycles are limited).
 * ------------------------------------------------------------------------- */
void selection_sort(int32_t *arr, uint8_t size)
{
    for (uint8_t i = 0U; i < (size - 1U); i++)
    {
        uint8_t min_idx = i;  /* Assume current element is minimum */

        /* Find minimum in remaining unsorted portion */
        for (uint8_t j = (i + 1U); j < size; j++)
        {
            if (arr[j] < arr[min_idx])
            {
                min_idx = j;
            }
        }

        /* Swap found minimum with first unsorted element */
        if (min_idx != i)
        {
            swap(&arr[i], &arr[min_idx]);
        }
    }
}

/* -------------------------------------------------------------------------
 * Function: insertion_sort
 * Description: Inserts each element into its correct position in sorted portion.
 *              BEST for nearly-sorted or small arrays (sensor data windows).
 *              Stable sort — preserves relative order of equal elements.
 * ------------------------------------------------------------------------- */
void insertion_sort(int32_t *arr, uint8_t size)
{
    for (uint8_t i = 1U; i < size; i++)
    {
        int32_t key = arr[i];  /* Element to insert */
        int8_t  j   = (int8_t)(i - 1);

        /* Shift elements larger than key one position to the right */
        while ((j >= 0) && (arr[j] > key))
        {
            arr[j+1] = arr[j];
            j--;
        }

        arr[j+1] = key;  /* Insert key at correct position */
    }
}

/* =========================================================================
 * SECTION 2: SEARCHING ALGORITHMS
 * ========================================================================= */

/* -------------------------------------------------------------------------
 * Function: linear_search
 * Description: Sequentially checks each element until target is found.
 *              Works on unsorted arrays. O(n) worst case.
 *              Used in embedded for small config tables or unsorted logs.
 * Parameters : arr    - array to search
 *              size   - number of elements
 *              target - value to find
 * Returns    : index of target, NOT_FOUND (-1) if not present
 * ------------------------------------------------------------------------- */
int32_t linear_search(const int32_t *arr, uint8_t size, int32_t target)
{
    for (uint8_t i = 0U; i < size; i++)
    {
        if (arr[i] == target)
        {
            return (int32_t)i;  /* Found at index i */
        }
    }
    return NOT_FOUND;
}

/* -------------------------------------------------------------------------
 * Function: binary_search
 * Description: Divides sorted array in half with each iteration.
 *              Requires SORTED array — O(log n) search.
 *              Critical for DTC (Diagnostic Trouble Code) lookup in AUTOSAR.
 *              Example: 1000 fault codes → max 10 comparisons needed.
 * Parameters : arr    - SORTED array to search
 *              size   - number of elements
 *              target - value to find
 * Returns    : index of target, NOT_FOUND (-1) if not present
 * ------------------------------------------------------------------------- */
int32_t binary_search(const int32_t *arr, uint8_t size, int32_t target)
{
    int32_t low  = 0;
    int32_t high = (int32_t)size - 1;

    while (low <= high)
    {
        /* Use low + (high-low)/2 to prevent overflow (vs (low+high)/2) */
        int32_t mid = low + (high - low) / 2;

        if (arr[mid] == target)
        {
            return mid;          /* Target found */
        }
        else if (arr[mid] < target)
        {
            low = mid + 1;       /* Target in right half */
        }
        else
        {
            high = mid - 1;      /* Target in left half */
        }
    }

    return NOT_FOUND;
}

/* =========================================================================
 * SECTION 3: MATRIX OPERATIONS
 * Used in: Sensor fusion, Kalman filter, ADAS coordinate transforms
 * ========================================================================= */

#define MAT_SIZE 3U

/* -------------------------------------------------------------------------
 * Function: matrix_add
 * Description: Adds two NxN matrices — used in Kalman filter prediction step.
 * ------------------------------------------------------------------------- */
void matrix_add(const int32_t a[MAT_SIZE][MAT_SIZE],
                const int32_t b[MAT_SIZE][MAT_SIZE],
                int32_t result[MAT_SIZE][MAT_SIZE])
{
    for (uint8_t i = 0U; i < MAT_SIZE; i++)
    {
        for (uint8_t j = 0U; j < MAT_SIZE; j++)
        {
            result[i][j] = a[i][j] + b[i][j];
        }
    }
}

/* -------------------------------------------------------------------------
 * Function: matrix_multiply
 * Description: Multiplies two NxN matrices — O(n³).
 *              Used in ADAS: rotation matrix for coordinate transformation.
 * ------------------------------------------------------------------------- */
void matrix_multiply(const int32_t a[MAT_SIZE][MAT_SIZE],
                     const int32_t b[MAT_SIZE][MAT_SIZE],
                     int32_t result[MAT_SIZE][MAT_SIZE])
{
    for (uint8_t i = 0U; i < MAT_SIZE; i++)
    {
        for (uint8_t j = 0U; j < MAT_SIZE; j++)
        {
            result[i][j] = 0;
            for (uint8_t k = 0U; k < MAT_SIZE; k++)
            {
                result[i][j] += a[i][k] * b[k][j];
            }
        }
    }
}

/* -------------------------------------------------------------------------
 * Function: matrix_transpose
 * Description: Transposes a matrix (rows ↔ columns) in-place.
 * ------------------------------------------------------------------------- */
void matrix_transpose(int32_t mat[MAT_SIZE][MAT_SIZE])
{
    for (uint8_t i = 0U; i < MAT_SIZE; i++)
    {
        for (uint8_t j = (i + 1U); j < MAT_SIZE; j++)
        {
            int32_t temp = mat[i][j];
            mat[i][j]   = mat[j][i];
            mat[j][i]   = temp;
        }
    }
}

static void print_matrix(const int32_t mat[MAT_SIZE][MAT_SIZE], const char *name)
{
    printf("Matrix %s:\n", name);
    for (uint8_t i = 0U; i < MAT_SIZE; i++)
    {
        printf("  [");
        for (uint8_t j = 0U; j < MAT_SIZE; j++)
        {
            printf("%4d", mat[i][j]);
        }
        printf(" ]\n");
    }
}

/* =========================================================================
 * MAIN
 * ========================================================================= */
int main(void)
{
    int32_t original[] = {64, 34, 25, 12, 22, 11, 90};
    uint8_t  size      = ARRAY_SIZE(original);
    int32_t  arr[7];

    printf("=== SORTING ALGORITHMS ===\n");
    print_array(original, size, "Original");

    /* Bubble Sort */
    memcpy(arr, original, sizeof(original));
    bubble_sort(arr, size);
    print_array(arr, size, "Bubble Sort");

    /* Selection Sort */
    memcpy(arr, original, sizeof(original));
    selection_sort(arr, size);
    print_array(arr, size, "Selection Sort");

    /* Insertion Sort */
    memcpy(arr, original, sizeof(original));
    insertion_sort(arr, size);
    print_array(arr, size, "Insertion Sort");

    /* --- Searching --- */
    printf("\n=== SEARCHING ALGORITHMS ===\n");
    int32_t sorted_arr[] = {5, 11, 17, 23, 38, 44, 56, 72, 89, 94};
    uint8_t  sorted_size = ARRAY_SIZE(sorted_arr);
    print_array(sorted_arr, sorted_size, "Sorted Array");

    int32_t targets[] = {38, 5, 94, 100};
    for (uint8_t i = 0U; i < 4U; i++)
    {
        int32_t t  = targets[i];
        int32_t li = linear_search(sorted_arr, sorted_size, t);
        int32_t bi = binary_search(sorted_arr, sorted_size, t);
        printf("Search %3d → Linear: %s | Binary: %s\n",
               t,
               (li != NOT_FOUND) ? "FOUND" : "NOT FOUND",
               (bi != NOT_FOUND) ? "FOUND" : "NOT FOUND");
    }

    /* --- Matrix Operations --- */
    printf("\n=== MATRIX OPERATIONS ===\n");
    int32_t A[MAT_SIZE][MAT_SIZE] = {{1,2,3},{4,5,6},{7,8,9}};
    int32_t B[MAT_SIZE][MAT_SIZE] = {{9,8,7},{6,5,4},{3,2,1}};
    int32_t R[MAT_SIZE][MAT_SIZE];

    print_matrix(A, "A");
    print_matrix(B, "B");

    matrix_add(A, B, R);
    print_matrix(R, "A + B");

    matrix_multiply(A, B, R);
    print_matrix(R, "A * B");

    matrix_transpose(A);
    print_matrix(A, "Transpose(A)");

    return 0;
}
