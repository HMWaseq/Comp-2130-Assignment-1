/****
 * Name: H M Wasequzzaman Dip
 * Student Number: T00658786
 * Assignment Number: 2
 * Due Date: September 18, 2025
 * Program Description:
 *   Same dataset as Assignment 1, reorganized to use functions:
 *     - total for one year (called 4x)
 *     - total for one country across 4 years (called 5x)
 *     - print one country's table line
 *     - grand total (sum of yearly totals)
 *   Output uses whole numbers (no decimals), right-aligned numeric columns,
 *   left-aligned country names, and centered title & year headers.
 ****/

#include <stdio.h>
#include <string.h>

/* ---- Allowed global constants (not variables) ---- */
#define NUM_COUNTRIES 5
#define NUM_YEARS     4
#define COUNTRY_W     16
#define NUM_W         12

/* ---- Function prototypes ---- */
int  year_total(const int china[], const int united_states[], const int germany[],
                const int united_kingdom[], const int france[], int year_index);
int  country_total(const int sales[], int len);
void print_country_line(const char *name, const int sales[], int len, int row_total);
int  grand_total(const int yearlyTotals[], int len);

int main(void) {
    /* Labels */
    const char *countries[NUM_COUNTRIES] = {
        "China", "United States", "Germany", "United Kingdom", "France"
    };
    const int years[NUM_YEARS] = { 2021, 2022, 2023, 2024 };

    /* Sales data (integers; one-dimensional arrays only) */
    int china[NUM_YEARS]          = { 3300000, 6500000, 7900000, 11000000 };
    int united_states[NUM_YEARS]  = {  600000,  800000, 1200000,   1700000 };
    int germany[NUM_YEARS]        = {  600000,  640000,  700000,    720000 };
    int united_kingdom[NUM_YEARS] = {  190000,  250000,  320000,    370000 };
    int france[NUM_YEARS]         = {  150000,  220000,  300000,    330000 };

    /* Totals (filled via function calls; no temps) */
    int countryTotals[NUM_COUNTRIES] = {0};
    int yearlyTotals[NUM_YEARS]      = {0};

    /* ---- Fill per-country totals (5 calls) ---- */
    countryTotals[0] = country_total(china,          NUM_YEARS);
    countryTotals[1] = country_total(united_states,  NUM_YEARS);
    countryTotals[2] = country_total(germany,        NUM_YEARS);
    countryTotals[3] = country_total(united_kingdom, NUM_YEARS);
    countryTotals[4] = country_total(france,         NUM_YEARS);

    /* ---- Fill per-year totals (4 calls) ---- */
    for (int y = 0; y < NUM_YEARS; ++y) {
        yearlyTotals[y] = year_total(china, united_states, germany,
                                     united_kingdom, france, y);
    }

    /* ---- Grand total from yearly totals (efficient) ---- */
    int grand = grand_total(yearlyTotals, NUM_YEARS);

    /* ---- Print table ---- */
    const int TABLE_W = COUNTRY_W + (NUM_YEARS + 1) * NUM_W;

    /* Centered title */
    {
        const char *title = "NEW EV CAR SALES";
        int tlen = (int)strlen(title);
        int left = (TABLE_W - tlen) / 2;
        printf("\n%*s%s\n\n", left, "", title);
    }

    /* Header row: Country + centered years + centered "Total" */
    printf("%-*s", COUNTRY_W, "Country");
    for (int y = 0; y < NUM_YEARS; ++y) {
        char buf[16];
        int n = snprintf(buf, sizeof(buf), "%d", years[y]);
        int left = (NUM_W - n) / 2, right = NUM_W - n - left;
        printf("%*s%s%*s", left, "", buf, right, "");
    }
    {
        const char *lbl = "Total";
        int n = (int)strlen(lbl);
        int left = (NUM_W - n) / 2, right = NUM_W - n - left;
        printf("%*s%s%*s\n", left, "", lbl, right, "");
    }

    /* Five country lines (function prints exactly one row) */
    print_country_line(countries[0], china,          NUM_YEARS, countryTotals[0]);
    print_country_line(countries[1], united_states,  NUM_YEARS, countryTotals[1]);
    print_country_line(countries[2], germany,        NUM_YEARS, countryTotals[2]);
    print_country_line(countries[3], united_kingdom, NUM_YEARS, countryTotals[3]);
    print_country_line(countries[4], france,         NUM_YEARS, countryTotals[4]);

    /* Totals row */
    printf("%-*s", COUNTRY_W, "Totals");
    for (int y = 0; y < NUM_YEARS; ++y) printf("%*d", NUM_W, yearlyTotals[y]);
    printf("%*d\n", NUM_W, grand);

    return 0;
}

/* ------------------------ Function Definitions (after main) ------------------------ */

/* Total EV sales for a single year (sum the 5 countries at index 'year_index'). */
int year_total(const int china[], const int united_states[], const int germany[],
               const int united_kingdom[], const int france[], int year_index) {
    return china[year_index] + united_states[year_index] + germany[year_index]
         + united_kingdom[year_index] + france[year_index];
}

/* Total EV sales for one country across all years. */
int country_total(const int sales[], int len) {
    int sum = 0;
    for (int i = 0; i < len; ++i) sum += sales[i];
    return sum;
}

/* Print exactly one country's line in the table. */
void print_country_line(const char *name, const int sales[], int len, int row_total) {
    printf("%-*s", COUNTRY_W, name);
    for (int i = 0; i < len; ++i) printf("%*d", NUM_W, sales[i]);
    printf("%*d\n", NUM_W, row_total);
}

/* Grand total: most efficient is to sum the already-computed yearly totals. */
int grand_total(const int yearlyTotals[], int len) {
    int total = 0;
    for (int i = 0; i < len; ++i) total += yearlyTotals[i];
    return total;
}
