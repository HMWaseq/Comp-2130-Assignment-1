// assignment2_pointers.c
// Purpose: Practice pointers (arrays as pointers, return via pointer params, pointer arithmetic)
// Prints EV sales with a Row Total column and a Year Total row (grand total bottom-right).

#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

#define COUNTRIES 5
#define YEARS     4

// ---------- Prototypes (all return via pointer params; no array indexing inside work fns) ----------
void computeYearTotal(const int *matrix, size_t rows, size_t cols, size_t yearIndex, long *outTotal);
void computeCountryTotal(const int *matrix, size_t rows, size_t cols, size_t countryIndex, long *outTotal);
void computeAllYearTotals(const int *matrix, size_t rows, size_t cols, long *yearTotals /* len=cols */);
void computeAllCountryTotals(const int *matrix, size_t rows, size_t cols, long *countryTotals /* len=rows */);
void computeGrandTotal(const int *matrix, size_t rows, size_t cols, long *outGrandTotal);

void printTableWithTotals(const char *const *countryNames,
                          const int *years,
                          const int *matrix, size_t rows, size_t cols,
                          const long *countryTotals,
                          const long *yearTotals,
                          long grandTotal);

// Address of element (r,c) for a row-major int matrix stored as a flat pointer
static inline const int* at(const int *base, size_t cols, size_t r, size_t c) {
    return base + (r * cols + c);
}

int main(void) {
    // Labels (change if your assignment specifies other names/years)
    const char *countryNames[COUNTRIES] = {
        "China", "United States", "Germany", "United Kingdom", "France"
    };
    const int years[YEARS] = { 2021, 2022, 2023, 2024 };

    // ====== DATA (replace with your real dataset to match your expected output) ======
    const int ev[COUNTRIES][YEARS] = {
        { 3500, 4200, 5600, 6100 }, // China
        { 1800, 2200, 3000, 3600 }, // United States
        {  900, 1100, 1500, 1700 }, // Germany
        {  850, 1000, 1200, 1400 }, // United Kingdom
        {  700,  800,  950, 1100 }  // France
    };
    // ================================================================================

    long yearTotals[YEARS] = {0};
    long countryTotals[COUNTRIES] = {0};
    long grandTotal = 0;

    // Compute all totals using pointer-based functions
    computeAllYearTotals(&ev[0][0], COUNTRIES, YEARS, yearTotals);
    computeAllCountryTotals(&ev[0][0], COUNTRIES, YEARS, countryTotals);
    computeGrandTotal(&ev[0][0], COUNTRIES, YEARS, &grandTotal);

    // Print a single integrated table with totals as final row/column
    printTableWithTotals(countryNames, years, &ev[0][0], COUNTRIES, YEARS,
                         countryTotals, yearTotals, grandTotal);

    return 0;
}

// --------------------------- Implementations ---------------------------

void computeYearTotal(const int *matrix, size_t rows, size_t cols, size_t yearIndex, long *outTotal) {
    long sum = 0;
    for (size_t r = 0; r < rows; ++r) {
        const int *elem = at(matrix, cols, r, yearIndex); // matrix + r*cols + yearIndex
        sum += *elem;
    }
    *outTotal = sum;
}

void computeCountryTotal(const int *matrix, size_t rows, size_t cols, size_t countryIndex, long *outTotal) {
    (void)rows; // not used here; keep for consistent signature
    long sum = 0;
    const int *rowPtr = matrix + (countryIndex * cols);
    const int *p = rowPtr;
    const int *end = rowPtr + cols;
    while (p < end) {
        sum += *p;
        ++p;
    }
    *outTotal = sum;
}

void computeAllYearTotals(const int *matrix, size_t rows, size_t cols, long *yearTotals) {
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
    const int *p = matrix;
    const int *end = matrix + (rows * cols);
    while (p < end) {
        sum += *p;
        ++p;
    }
    *outGrandTotal = sum;
}

void printTableWithTotals(const char *const *countryNames,
                          const int *years,
                          const int *matrix, size_t rows, size_t cols,
                          const long *countryTotals,
                          const long *yearTotals,
                          long grandTotal)
{
    const char *BOLD   = "\x1b[1m";
    const char *CYAN   = "\x1b[36m";
    const char *GREEN  = "\x1b[32m";
    const char *YELLOW = "\x1b[33m";
    const char *RESET  = "\x1b[0m";

    // Title
    printf("%s%sEV Sales Table (Countries x Years)%s\n", BOLD, CYAN, RESET);

    // Header row: years + "Row Total" column
    printf("%-18s", "Country");
    for (size_t c = 0; c < cols; ++c) {
        printf("%10d", years[c]);
    }
    printf("%s%14s%s\n", BOLD, "Row Total", RESET);

    // Body: each country row + its row total
    for (size_t r = 0; r < rows; ++r) {
        printf("%-18s", countryNames[r]);
        for (size_t c = 0; c < cols; ++c) {
            const int *elem = at(matrix, cols, r, c);
            printf("%10d", *elem);
        }
        printf("%s%14ld%s\n", GREEN, countryTotals[r], RESET);
    }

    // Footer: year totals row + grand total in bottom-right
    printf("%-18s", "Year Total");
    for (size_t c = 0; c < cols; ++c) {
        printf("%s%10ld%s", GREEN, yearTotals[c], RESET);
    }
    printf("%s%14ld%s\n", YELLOW, grandTotal, RESET);
}
