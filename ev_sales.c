/****
 * Name: H M Wasequzzaman Dip
 * Student Number:T00658786
 * Assignment Number: 1
 * Due Date:  September 18, 2025
 * Program Description:
 *   Calculates and prints a neatly formatted table of new EV car sales by country (China,
 *   United States, Germany, United Kingdom, France) for the years 2021–2024.
 *   Data are stored in one-dimensional arrays (initialization lists). No two-dimensional arrays
 *   or global variables are used (only global #define constants for sizes).
 *   The program computes:
 *     - per-country totals (row totals)
 *     - per-year totals (column totals)
 *     - the grand total (bottom-right)
 *   Output uses one decimal place and right alignment for numbers, with left-aligned country
 *   names and approximately centered year headers.
 ****/

#include <stdio.h>   /* printf, puts */ 

/* Global constants allowed by spec */
#define NUM_COUNTRIES 5
#define NUM_YEARS     4

int main(void)
{
    /* Country names as array of pointers to string literals */
    const char *countries[NUM_COUNTRIES] = {
        "China", "United States", "Germany", "United Kingdom", "France"
    };

    /* Year labels */
    const int years[NUM_YEARS] = { 2021, 2022, 2023, 2024 };

    /* Sales data: ONE-DIMENSIONAL arrays per country (no 2D arrays) */
    /* Values are units (no commas in printing), will show with one decimal place. */
    double china[NUM_YEARS]         = { 3300000, 6500000, 7900000, 11000000 };
    double united_states[NUM_YEARS] = {  600000,  800000, 1200000,   1700000 };
    double germany[NUM_YEARS]       = {  600000,  640000,  700000,    720000 };
    double united_kingdom[NUM_YEARS]= {  190000,  250000,  320000,    370000 };
    double france[NUM_YEARS]        = {  150000,  220000,  300000,    330000 };

    /* Totals (computed by code, not hard-coded) */
    double countryTotals[NUM_COUNTRIES] = {0};
    double yearlyTotals[NUM_YEARS]      = {0};
    double grandTotal = 0.0;

    /* ---- Compute per-country totals ---- */
    for (int y = 0; y < NUM_YEARS; ++y) countryTotals[0] += china[y];
    for (int y = 0; y < NUM_YEARS; ++y) countryTotals[1] += united_states[y];
    for (int y = 0; y < NUM_YEARS; ++y) countryTotals[2] += germany[y];
    for (int y = 0; y < NUM_YEARS; ++y) countryTotals[3] += united_kingdom[y];
    for (int y = 0; y < NUM_YEARS; ++y) countryTotals[4] += france[y];

    /* ---- Compute per-year totals ---- */
    for (int y = 0; y < NUM_YEARS; ++y) {
        yearlyTotals[y] =
            china[y] + united_states[y] + germany[y] + united_kingdom[y] + france[y];
        grandTotal += yearlyTotals[y];
    }

    /* ---- Print formatted table ---- */
    puts("        NEW EV CAR SALES");   /* Title line */

    /* Header row: Country + year columns + Total label */
    /* Country column ~ left aligned width 16; numbers right-aligned width 12 */
    printf("\n%-16s", "Country");
    for (int y = 0; y < NUM_YEARS; ++y) {
        /* Print year labels roughly centered by using a numeric field width */
        printf("%12d", years[y]);
    }
    printf("%12s\n", "Total");

    /* Data rows for each country */
    /* China */
    printf("%-16s", countries[0]);
    for (int y = 0; y < NUM_YEARS; ++y) printf("%12.1f", china[y]);
    printf("%12.1f\n", countryTotals[0]);

    /* United States */
    printf("%-16s", countries[1]);
    for (int y = 0; y < NUM_YEARS; ++y) printf("%12.1f", united_states[y]);
    printf("%12.1f\n", countryTotals[1]);

    /* Germany */
    printf("%-16s", countries[2]);
    for (int y = 0; y < NUM_YEARS; ++y) printf("%12.1f", germany[y]);
    printf("%12.1f\n", countryTotals[2]);

    /* United Kingdom */
    printf("%-16s", countries[3]);
    for (int y = 0; y < NUM_YEARS; ++y) printf("%12.1f", united_kingdom[y]);
    printf("%12.1f\n", countryTotals[3]);

    /* France */
    printf("%-16s", countries[4]);
    for (int y = 0; y < NUM_YEARS; ++y) printf("%12.1f", france[y]);
    printf("%12.1f\n", countryTotals[4]);

    /* Totals row */
    printf("%-16s", "Totals");
    for (int y = 0; y < NUM_YEARS; ++y) printf("%12.1f", yearlyTotals[y]);
    printf("%12.1f\n", grandTotal);

    return 0;
}
```
