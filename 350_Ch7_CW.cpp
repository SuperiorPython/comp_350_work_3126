// ============================================================
//  CS Operating Systems â€” Chapter 7 Classwork
//  Page Replacement Algorithms
//
//  Instructions:
//    1. Read through the provided FIFO implementation first.
//       It shows you the pattern your LRU should follow.
//    2. Run the verification example and confirm FIFO gives 8 faults.
//    3. Implement lru() so it produces 6 faults on the same string.
//    4. Uncomment the full simulation in main() and run both.
//    5. Answer the reflection questions at the bottom.
// ============================================================

#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <algorithm>
#include <random>
#include <climits>

// ============================================================
//  PROVIDED: Reference String Generator
//  DO NOT MODIFY THIS FUNCTION.
//
//  Models realistic program memory behavior:
//    - Process stays within a small "locus" of pages (locality)
//    - Locus shifts right over time (sequential execution)
//    - Occasionally jumps to a new location (function calls/branches)
// ============================================================
std::vector<int> generateReferenceString(
    int P,       // total number of virtual pages
    int s,       // starting page of the locus
    int e,       // size of the locus (how many pages are "active")
    int pp,      // accesses per page before locus shifts
    double t,    // probability of a random transition (0.0â€“1.0)
    int length   // how many references to generate
) {
    std::vector<int> rs;
    rs.reserve(length);
    std::mt19937 rng(42);  // fixed seed â€” everyone gets the same string
    std::uniform_real_distribution<double> prob(0.0, 1.0);
    std::uniform_int_distribution<int> locus_offset(0, e);

    while ((int)rs.size() < length) {
        // Generate accesses within the current locus
        int accesses = e * pp;
        for (int i = 0; i < accesses && (int)rs.size() < length; i++) {
            rs.push_back((s + locus_offset(rng)) % P);
        }
        // Either transition to a random location or shift locus right by 1
        if (prob(rng) < t) {
            std::uniform_int_distribution<int> jump(0, P - 1);
            s = jump(rng);
        } else {
            s = (s + 1) % P;
        }
    }
    return rs;
}

// ============================================================
//  PROVIDED: FIFO Page Replacement
//
//  Study this before writing LRU â€” the structure is your template.
//
//  Strategy: evict the page that has been in memory the LONGEST.
//  Data structure: a queue tracks load order (front = oldest).
// ============================================================
int fifo(const std::vector<int>& rs, int frames) {
    std::vector<int> memory;    // pages currently in RAM
    std::queue<int> load_order; // tracks which page was loaded first
    int faults = 0;

    for (int page : rs) {
        // Check for a hit â€” page is already in memory
        if (std::find(memory.begin(), memory.end(), page) != memory.end()) {
            continue;  // hit: no fault, nothing to do
        }

        // Page fault
        faults++;

        if ((int)memory.size() < frames) {
            // Frames available â€” load without eviction
            memory.push_back(page);
            load_order.push(page);
        } else {
            // Memory full â€” evict the oldest page (front of queue)
            int evict = load_order.front();
            load_order.pop();

            // Swap evicted page out of memory
            auto it = std::find(memory.begin(), memory.end(), evict);
            *it = page;

            // Record new page's load time
            load_order.push(page);
        }
    }
    return faults;
}

// ============================================================
//  TODO: LRU Page Replacement
//
//  Strategy: evict the page that was used LEAST RECENTLY.
//  Key idea: after every access (hit OR fault), update that
//  page's "last used" time. On a fault, evict the page whose
//  last-used time is smallest (furthest in the past).
//
//  Suggested data structure:
//    std::unordered_map<int, int> last_used;
//    Maps: page number â†’ index i of the most recent access
//
//  To find the LRU page among residents:
//    Loop over memory[], look up last_used[page] for each,
//    and find the one with the smallest value.
//
//  Expected output on the verification string: 6 faults
// ============================================================
int lru(const std::vector<int>& rs, int frames) {
    std::vector<int> memory;                 // pages currently in RAM
    std::unordered_map<int, int> last_used;  // page â†’ index of last access
    int faults = 0;

    for (int i = 0; i < (int)rs.size(); i++) {
        int page = rs[i];

        // TODO (1): Check if page is in memory.
        //           If yes: update last_used[page] = i, then continue.


        // TODO (2): Page fault â€” increment faults.


        // TODO (3): If memory is not full, just push_back the page.


        // TODO (4): If memory IS full:
        //           - Loop over memory to find the page with the
        //             smallest last_used value (that's the LRU victim).
        //           - Replace it in memory with the new page.


        // TODO (5): Update last_used[page] = i for the newly loaded page.
        //           (Hits are already handled in TODO 1 â€” both paths must update recency.)

    }
    return faults;
}

// ============================================================
//  PROVIDED: Print comparison results
// ============================================================
void printResults(const std::string& label,
                  const std::vector<int>& rs,
                  int frames) {
    int f = fifo(rs, frames);
    int l = lru(rs, frames);

    std::cout << "  [" << label << "] "
              << frames << " frames â€” "
              << "FIFO: " << f << "  |  "
              << "LRU: "  << l << "\n";
}

// ============================================================
//  main()
// ============================================================
int main() {

    // ----------------------------------------------------------
    //  STEP 1: Verification
    //  Run this first. Before touching the simulation, make sure
    //  your LRU implementation matches the expected fault counts.
    //
    //  Expected:  FIFO = 8 faults   LRU = 6 faults
    // ----------------------------------------------------------
    std::cout << "=== Verification (3 frames) ===\n";
    std::cout << "Reference string: 1 2 3 1 2 4 1 2 3 4\n";
    std::vector<int> test_rs = {1, 2, 3, 1, 2, 4, 1, 2, 3, 4};
    printResults("test", test_rs, 3);
    std::cout << "Expected:         FIFO=8, LRU=6\n\n";

    // ----------------------------------------------------------
    //  STEP 2: Full Simulation
    //  Uncomment the block below AFTER your verification passes.
    // ----------------------------------------------------------

    /*
    // High locality: small locus (e=5), stays in one region
    // Models a process doing intensive work in a small code/data area
    std::vector<int> high_loc = generateReferenceString(50, 0, 5, 10, 0.01, 500);

    // Low locality: large locus (e=20), jumps around often
    // Models thrashing-like behavior â€” no stable working set
    std::vector<int> low_loc = generateReferenceString(50, 0, 20, 2, 0.30, 500);

    std::cout << "=== High Locality (500 references, P=50 pages) ===\n";
    for (int f = 2; f <= 7; f++) printResults("high", high_loc, f);

    std::cout << "\n=== Low Locality (500 references, P=50 pages) ===\n";
    for (int f = 2; f <= 7; f++) printResults("low",  low_loc,  f);
    */

    return 0;
}
