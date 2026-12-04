// ============================================================================
// Sorting.h                   (Student 3 - Sorting Algorithms)
// Manually implemented sorting algorithms (no std::sort).
// They sort a COPY that the caller passes in, so the stored data keeps its
// original order (sorted by ID).
// ============================================================================
#ifndef SORTING_H
#define SORTING_H

#include "Transaction.h"
#include <vector>

namespace Sorting {

    // Selection Sort by amount. O(n^2) comparisons, at most n-1 swaps.
    void selectionSortByAmount(std::vector<Transaction>& list, bool ascending);

    // Insertion Sort by date (oldest first). Stable: same-date items keep their order.
    void insertionSortByDate(std::vector<Transaction>& list);

    // Selection Sort by category name (A-Z), then by date, then by ID.
    void selectionSortByCategory(std::vector<Transaction>& list);

    // Wrappers with the names used in the project specification.
    void sortByAmountAscending(std::vector<Transaction>& list);
    void sortByAmountDescending(std::vector<Transaction>& list);
    void sortByDate(std::vector<Transaction>& list);
    void sortByCategory(std::vector<Transaction>& list);
}

#endif
