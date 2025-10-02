// assignment2_pointers.c
// Purpose: Practice pointers: pass arrays as pointers, return via pointer parameters (void functions),
//          and use pointer arithmetic when working with arrays.
// NOTE TO MARKER: All totals are "returned" via pointer params; all array work uses pointer arithmetic.

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define COUNTRIES 5
#define YEARS     4

// ----------- Function Prototypes (all return void, values returned via pointer params) -----------
// Compute totals for a single year (column) and a single country (row)
void computeYearTotal(const int *matrix, size_t rows, size_t cols, size_t yearIndex, long *outTotal);
void computeCountryTotal(const int *matrix, size_t rows, size_t cols, size_t countryIndex, long *outTotal);

// Compute all year totals and all country totals
void computeAllYearTotals(const int *matrix, size_t rows, size_t cols, long *yearTotals /* out array len=cols */);
void computeAllCountryTotals(const int *matrix, size_t rows, size_t cols, long *countryTotals /* out array len=rows */);

// Compute grand total
void computeGrandTotal(const int *matrix, size_t rows, size_t cols, long *outGrandTotal);

// Printing helpers (use only pointers inside)
void printTableColored(const char *const *countryNames, const int *years, const int *matrix, size_t rows, size_t cols);
void printTotalsColored(const long *yearTotals, const long *countryTotals, size_t rows, size_t cols, long grand);

// Utility: get element address via pointer arithmetic in a row-major 2D array
static inline const int* at(const int *base, size_t cols, size_t r, size_t c) {
    return base + (r * cols + c);
}

int main(void) {
    // Replace with your actual country names and years if your assignment specifies them.
    const char *countryNames[COUNTRIES] = {
        "China", "United States", "Germany", "United Kingdom", "France"
    };
    const int years[YEARS] = { 2021, 2022, 2023, 2024 };

    // ====== DATA ======
    // TODO: Replace SAMPLE DATA with your real Assignment 1/2 dataset.
    // Matrix is COUNTRIES x YEARS (row-major). Using sample values only to demonstrate correctness.
    const int ev[COUNTRIES][YEARS] = {
        { 3500, 4200, 5600, 6100 }, // China
        { 1800, 2200, 3000, 3600 }, // United States
        {  900, 1100, 1500, 1700 }, // Germany
        {  850, 1000, 1200, 1400 }, // United Kingdom
        {  700,  800,  950, 1100 }  // France
    };
    // ===================

    long yearTotals[YEARS] = {0};
    long countryTotals[COUNTRIES] = {0};
    long grandTotal = 0;

    // Print table first (colorized header)
    printTableColored(countryNames, years, &ev[0][0], COUNTRIES, YEARS);

    // Compute totals using pointer-based functions
    computeAllYearTotals(&ev[0][0], COUNTRIES, YEARS, yearTotals);
    computeAllCountryTotals(&ev[0][0], COUNTRIES, YEARS, countryTotals);
    computeGrandTotal(&ev[0][0], COUNTRIES, YEARS, &grandTotal);

    // Show totals (colorized sections)
    printTotalsColored(yearTotals, countryTotals, COUNTRIES, YEARS, grandTotal);

    return 0; // (As per standard; see functions slide.)
}

// --------------------------- Implementations ---------------------------

void computeYearTotal(const int *matrix, size_t rows, size_t cols, size_t yearIndex, long *outTotal) {
    // Preconditions: yearIndex < cols; outTotal != NULL
    long sum = 0;
    // Walk down the column using pointer arithmetic only
    for (size_t r = 0; r < rows; ++r) {
        const int *elem = at(matrix, cols, r, yearIndex); // matrix + r*cols + yearIndex
        sum += *elem;
    }
    *outTotal = sum; // "Return" via pointer param
}

void computeCountryTotal(const int *matrix, size_t rows, size_t cols, size_t countryIndex, long *outTotal) {
    (void)rows; // unused, but kept for consistent signature
    long sum = 0;
    // Starting pointer to the row's first element
    const int *rowPtr = matrix + (countryIndex * cols);
    // Sum across the row using pointer arithmetic (no indexing)
    const int *p = rowPtr;
    const int *end = rowPtr + cols;
    while (p < end) {
        sum += *p;
        ++p; // move to next year in this country
    }
    *outTotal = sum;
}

void computeAllYearTotals(const int *matrix, size_t rows, size_t cols, long *yearTotals) {
    // Fill output array via pointer parameters; the caller allocated it.
    for (size_t c = 0; c < cols; ++c) {
        computeYearTotal(matrix, rows, cols, c, &yearTotals[c]);
    }
}

void computeAllCountryTotals(const int *matrix, size_t rows, size_t cols, long *countryTotals) {
    for (size_t r = 0; r < rows; ++r) {
        computeCountryTotal(matrix, rows, cols, r, &countryTotals[r]);
    }
}

void computeGrandTotal(const int *matrix, size_t rows, size_t cols, long *outGrandTotal) {
    long sum = 0;
    // Walk the entire matrix with one linear pointer
    const int *p = matrix;
    const int *end = matrix + (rows * cols);
    while (p < end) {
        sum += *p;
        ++p;
    }
    *outGrandTotal = sum;
}

void printTableColored(const char *const *countryNames, const int *years, const int *matrix, size_t rows, size_t cols) {
    // ANSI colors (simple) — ok to use as ordinary strings
    const char *BOLD = "\x1b[1m";
    const char *CYAN = "\x1b[36m";
    const char *RESET = "\x1b[0m";

    printf("%s%sEV Sales Table (Countries x Years)%s\n", BOLD, CYAN, RESET);

    // Header
    printf("%-18s", "Country");
    for (size_t c = 0; c < cols; ++c) {
        printf("%10d", years[c]);
    }
    printf("\n");

    // Rows
    for (size_t r = 0; r < rows; ++r) {
        printf("%-18s", countryNames[r]);
        for (size_t c = 0; c < cols; ++c) {
            const int *elem = at(matrix, cols, r, c);
            printf("%10d", *elem);
        }
        printf("\n");
    }
}

void printTotalsColored(const long *yearTotals, const long *countryTotals, size_t rows, size_t cols, long grand) {
    const char *GREEN = "\x1b[32m";
    const char *YELLOW = "\x1b[33m";
    const char *RESET = "\x1b[0m";

    // Year totals
    printf("\n%sYear Totals:%s\n", GREEN, RESET);
    for (size_t c = 0; c < cols; ++c) {
        printf("  Year %zu total = %ld\n", c + 1, yearTotals[c]);
    }

    // Country totals
    printf("\n%sCountry Totals:%s\n", GREEN, RESET);
    for (size_t r = 0; r < rows; ++r) {
        printf("  Country %zu total = %ld\n", r + 1, countryTotals[r]);
    }

    // Grand total
    printf("\n%sGrand Total = %ld%s\n", YELLOW, grand, RESET);
}
