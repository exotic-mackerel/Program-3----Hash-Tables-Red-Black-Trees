// tests.cpp -- your own tests for HashMap and TreeMap.
//
// Name: Markelle Angelo Castro
// SDSU ID: 133550388
//
// Build and run with sanitizers:   make test
//
// Write tests for every public function, including edge cases. A few
// examples are provided to show the style. You will be asked about your
// tests in your code defense (for example, "which test would catch a
// missing rotation?").

#include <iostream>
#include <string>

// CLAUDE CODE
#include <stdexcept>
#include <vector>
#include <cstddef>

#include "HashMap.h"
#include "TreeMap.h"

// ---- Minimal test harness (no external libraries needed) ----
static int g_checks = 0;
static int g_failures = 0;

#define CHECK(expr)                                                     \
    do {                                                                \
        ++g_checks;                                                     \
        if (!(expr)) {                                                  \
            ++g_failures;                                               \
            std::cerr << "FAIL " << __FILE__ << ":" << __LINE__         \
                      << "  " #expr "\n";                               \
        }                                                               \
    } while (0)

// CLAUDE CODE
static std::string key(int i) { return "key" + std::to_string(i); }

// Largest legal red-black height for n nodes, 2*log2(n+1), rounded up.
static int heightBound(std::size_t n) {
    int log = 0;
    for (std::size_t x = n + 1; x > 1; x = (x + 1) / 2) ++log;
    return 2 * log;
}

// ---- HashMap tests ----

static void testHashMapEmpty() {
    HashMap<int> m;
    CHECK(m.empty());
    CHECK(m.size() == 0);
    CHECK(!m.contains("anything"));
    CHECK(!m.get("anything").has_value());

    // CLAUDE CODE
    CHECK(m.bucketCount() == 16);
    CHECK(m.loadFactor() == 0.0);
    CHECK(m.longestChain() == 0);
    CHECK(!m.remove("anything"));
    CHECK(HashMap<int>(7).bucketCount() == 7);
}

static void testHashMapPutGet() {
    HashMap<int> m;
    CHECK(m.put("apple", 1));
    CHECK(m.get("apple") == 1);
    CHECK(!m.put("apple", 2));   // replace, not insert
    CHECK(m.get("apple") == 2);
    CHECK(m.size() == 1);

    // CLAUDE CODE
    CHECK(m.put("zero", 0));                   // 0 is a value, not "absent"
    CHECK(m.get("zero") == 0);
    CHECK(m.contains("zero"));
    CHECK(m.longestChain() >= 1);
    CHECK(m.hashString("ab") != m.hashString("ba"));
}

// TODO: more HashMap tests (remove, resizing, collisions, many keys, ...)
// CLAUDE CODE

static void testHashMapRemove() {
    HashMap<int> m(2);                         // few buckets -> shared chains
    for (int i = 0; i < 4; ++i) m.put(key(i), i);
    CHECK(m.longestChain() >= 2);              // collisions happened
    CHECK(!m.remove("missing"));               // missing key
    CHECK(m.size() == 4);
    CHECK(m.remove(key(1)));
    CHECK(!m.remove(key(1)));                  // already gone
    CHECK(!m.contains(key(1)));
    CHECK(m.get(key(0)) == 0 && m.get(key(2)) == 2 && m.get(key(3)) == 3);
    CHECK(m.size() == 3);
    CHECK(m.remove(key(0)) && m.remove(key(2)) && m.remove(key(3)));
    CHECK(m.empty());
    CHECK(m.bucketCount() == 2);               // remove never shrinks
}

static void testHashMapManyKeys() {
    HashMap<int> m;
    const int N = 5000;
    int growths = 0;
    bool loadOk = true;
    for (int i = 0; i < N; ++i) {
        std::size_t before = m.bucketCount();
        m.put(key(i), i);
        if (m.bucketCount() > before) ++growths;
        if (m.loadFactor() > 2.0) loadOk = false;
    }
    CHECK(loadOk);
    CHECK(growths >= 3);                       // several resizes
    CHECK(m.size() == static_cast<std::size_t>(N));
    bool allFound = true;
    for (int i = 0; i < N; ++i)
        if (m.get(key(i)) != i) allFound = false;
    CHECK(allFound);

    HashMap<int> one(1);                       // smallest legal table
    bool oneOk = true;
    for (int i = 0; i < 100; ++i) {
        one.put(key(i), i);
        if (one.loadFactor() > 2.0) oneOk = false;
    }
    CHECK(oneOk);
    CHECK(one.get(key(99)) == 99);
}


// ---- TreeMap tests ----

static void testTreeMapEmpty() {
    TreeMap<int, int> t;
    CHECK(t.empty());
    CHECK(t.height() == -1);
    CHECK(!t.floorKey(5).has_value());
    CHECK(t.keys().empty());

    // CLAUDE CODE
    CHECK(t.size() == 0);
    CHECK(!t.contains(1));
    CHECK(!t.get(1).has_value());
}

// TODO: more TreeMap tests (ordering, floorKey cases, height bound, ...)
// CLAUDE CODE

static void testTreeMapPutGetReplace() {
    TreeMap<int, int> t;
    CHECK(t.put(2, 20));
    CHECK(t.height() == 0);                    // one node
    CHECK(t.put(1, 10));
    CHECK(t.put(3, 30));
    CHECK(t.height() == 1);
    int before = t.height();
    CHECK(!t.put(2, 99));                      // replace
    CHECK(t.size() == 3);
    CHECK(t.height() == before);               // shape unchanged
    CHECK(t.get(2) == 99);
    CHECK(t.contains(3));
    CHECK(!t.contains(4));
    CHECK((t.keys() == std::vector<int>{1, 2, 3}));
}

static void testTreeMapSortedInsertion() {
    TreeMap<int, int> t;
    const int N = 5000;
    for (int i = 0; i < N; ++i) t.put(i, i);   // ascending order
    CHECK(t.size() == static_cast<std::size_t>(N));
    CHECK(t.height() <= heightBound(t.size()));
    CHECK(t.height() >= 11);                   // >= floor(log2 5000) - 1
    std::vector<int> ks = t.keys();
    bool sorted = ks.size() == static_cast<std::size_t>(N);
    for (int i = 0; i < N && sorted; ++i)
        if (ks[static_cast<std::size_t>(i)] != i) sorted = false;
    CHECK(sorted);
    CHECK(t.get(4321) == 4321);
}

static void testTreeMapFloorKey() {
    TreeMap<int, int> t;
    for (int k : {30, 10, 50, 20, 40}) t.put(k, 0);
    CHECK(!t.floorKey(9).has_value());         // below the smallest key
    CHECK(t.floorKey(10) == 10);
    CHECK(t.floorKey(25) == 20);               // between keys
    CHECK(t.floorKey(50) == 50);
    CHECK(t.floorKey(999) == 50);              // above the largest key
}

static void testTreeMapRemoveStub() {
    // remove is extra credit; the stub throws. Replace this if you implement it.
    TreeMap<int, int> t;
    t.put(1, 1);
    bool threw = false;
    try { t.remove(1); } catch (const std::logic_error&) { threw = true; }
    CHECK(threw);
}

int main() {
    // Checks: Constructors, empty, size, bucketCount, loadFactor, longestChain, get, contains, and remove on an empty map
    // Bugs: DivideCrash or divide-by-zero on an empty table
    testHashMapEmpty();

    // Checks: put, get, contains, hashString. Replacing a value; a stored 0; order-sensitive hash
    // Bugs: Replace growing size; 0 treated as absent
    testHashMapPutGet();

    // Checks: 	empty, size, height (-1), floorKey, keys, get, contains on an empty tree
    // Bugs: Null-root crash
    testTreeMapEmpty();



    // CLAUDE CODE
    // Checks: remove, size, bucketCount. Colliding chains, missing key, double remove, buckets never shrink
    // Bugs: Broken chain unlinking; lost neighbours
    testHashMapRemove();

    // Checks: 	put, get, loadFactor, bucketCount. 5,000 keys over several resizes; table that starts with 1 bucket
    // Bugs: 1-bucket table never grows, so load factor passes 2.0
    testHashMapManyKeys();


    // Checks: 	put, get, contains, keys, height. Replace keeps size and shape; height 0 for one node, 1 for three
    // Bugs: height() is one too low (missing +1)
    testTreeMapPutGetReplace();

    // Checks: put, get, keys, height. 5,000 keys in ascending order, height bound, sorted output
    // Bugs: Missing rotation or color flip (tall tree)
    testTreeMapSortedInsertion();

    // Checks: floorKey below the smallest key, exact match, between keys, above the largest
    // Bugs: Wrong branch or off-by-one in floor search
    testTreeMapFloorKey();

    // Checks: remove (extra credit stub) throws logic_error
    // Bugs: Stub silently changing the tree
    testTreeMapRemoveStub();

    std::cout << (g_checks - g_failures) << " / " << g_checks
              << " checks passed\n";
    return g_failures == 0 ? 0 : 1;
}
