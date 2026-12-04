// ============================================================================
// Sorting.cpp                 (Student 3 - Sorting Algorithms)
// ============================================================================
#include "Sorting.h"

namespace {
    void swapTransactions(Transaction& a, Transaction& b) {
        Transaction temp = a;
        a = b;
        b = temp;
    }

    // Returns true if 'a' should come before 'b' when sorting by category.
    bool categoryComesFirst(const Transaction& a, const Transaction& b) {
        if (a.category != b.category) {
            return a.category < b.category;
        }
        if (a.date != b.date) {
            return a.date < b.date;
        }
        return a.id < b.id;
    }
}

namespace Sorting {

    // -----------------------------------------------------------------------
    // Selection Sort
    // For each position i, find the smallest (or largest) remaining element
    // in [i, n) and swap it into position i.
    //   Pass 1 places the 1st element, pass 2 the 2nd, ...
    // Comparisons: n(n-1)/2  ->  O(n^2).   Swaps: at most n-1.
    // Ties are broken by ID so the output is always predictable.
    // -----------------------------------------------------------------------
    void selectionSortByAmount(std::vector<Transaction>& list, bool ascending) {
        int n = static_cast<int>(list.size());
        for (int i = 0; i < n - 1; i++) {
            int chosen = i;
            for (int j = i + 1; j < n; j++) {
                bool better;
                if (list[j].amount == list[chosen].amount) {
                    better = list[j].id < list[chosen].id;
                } else if (ascending) {
                    better = list[j].amount < list[chosen].amount;
                } else {
                    better = list[j].amount > list[chosen].amount;
                }
                if (better) {
                    chosen = j;
                }
            }
            if (chosen != i) {
                swapTransactions(list[i], list[chosen]);
            }
        }
    }

    // -----------------------------------------------------------------------
    // Insertion Sort
    // Take each element and shift bigger elements one place right until the
    // correct position for it is found (like sorting playing cards in a hand).
    // Dates are "YYYY-MM-DD", so normal string comparison gives time order.
    // Worst case O(n^2), but O(n) when the list is already almost sorted.
    // It is STABLE: transactions on the same date keep their ID order.
    // -----------------------------------------------------------------------
    void insertionSortByDate(std::vector<Transaction>& list) {
        for (size_t i = 1; i < list.size(); i++) {
            Transaction current = list[i];
            int j = static_cast<int>(i) - 1;
            while (j >= 0 && list[j].date > current.date) {
                list[j + 1] = list[j];  // shift right
                j--;
            }
            list[j + 1] = current;
        }
    }

    void selectionSortByCategory(std::vector<Transaction>& list) {
        int n = static_cast<int>(list.size());
        for (int i = 0; i < n - 1; i++) {
            int smallest = i;
            for (int j = i + 1; j < n; j++) {
                if (categoryComesFirst(list[j], list[smallest])) {
                    smallest = j;
                }
            }
            if (smallest != i) {
                swapTransactions(list[i], list[smallest]);
            }
        }
    }

    void sortByAmountAscending(std::vector<Transaction>& list) {
        selectionSortByAmount(list, true);
    }

    void sortByAmountDescending(std::vector<Transaction>& list) {
        selectionSortByAmount(list, false);
    }

    void sortByDate(std::vector<Transaction>& list) {
        insertionSortByDate(list);
    }

    void sortByCategory(std::vector<Transaction>& list) {
        selectionSortByCategory(list);
    }
}
