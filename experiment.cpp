// experiment.cpp -- measurements for Part C.
//
// Name: Markelle Angelo Castro
// SDSU ID: 133550388
//
// Build:  make experiment
// Run:    ./experiment <your SDSU ID>
//
// The program writes four CSV files in the current directory. The headers
// are fixed so the instructor or ISA can re-run your program and compare
// results; do not change them. Fill in each TODO block.

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <unordered_set>
#include <vector>

#include "HashMap.h"
#include "TreeMap.h"

// ---- Provided helpers: do not modify ----

// These helpers use only the raw output of std::mt19937_64, which the C++
// standard fixes exactly, so results are identical on every compiler and OS.
// (std::uniform_int_distribution and std::shuffle are NOT portable this way.)

// n distinct random lowercase keys of length 8-12, reproducible from seed.
static std::vector<std::string> makeKeys(std::uint64_t seed, std::size_t n) {
    std::mt19937_64 rng(seed);
    std::unordered_set<std::string> seen;
    std::vector<std::string> keys;
    keys.reserve(n);
    while (keys.size() < n) {
        std::string s(static_cast<std::size_t>(8 + rng() % 5), 'a');
        for (char& c : s) c = static_cast<char>('a' + rng() % 26);
        if (seen.insert(s).second) keys.push_back(s);
    }
    return keys;
}

// The integers 0..n-1 in a random order, reproducible from seed (Fisher-Yates).
[[maybe_unused]] static std::vector<int> shuffledInts(std::uint64_t seed, int n) {
    std::vector<int> v(static_cast<std::size_t>(n));
    std::iota(v.begin(), v.end(), 0);
    std::mt19937_64 rng(seed);
    for (std::size_t i = v.size(); i > 1; --i)
        std::swap(v[i - 1], v[rng() % i]);
    return v;
}

// A deliberately weak hash: the sum of the character codes.
[[maybe_unused]] static std::size_t weakHash(const std::string& s) {
    std::size_t h = 0;
    for (unsigned char c : s) h += c;
    return h;
}

// Seconds elapsed while running f().
template <class F>
static double timeIt(F f) {
    auto start = std::chrono::steady_clock::now();
    f();
    auto stop = std::chrono::steady_clock::now();
    return std::chrono::duration<double>(stop - start).count();
}

// ---- Experiments ----

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <SDSU ID>\n";
        return 1;
    }
    const std::uint64_t seed = std::strtoull(argv[1], nullptr, 10);
    const std::size_t N = 200000;
    const std::vector<std::string> keys = makeKeys(seed, N);

    // E1: HashMap growth. Insert all N keys into one HashMap<int>, starting
    // from the default constructor. After every 1000th insert, write one row.
    {
        std::ofstream out("hash_growth.csv");
        out << "n,bucket_count,load_factor,longest_chain\n";
        //
        HashMap<int> testMap;
        // Inserts N keys into testMap.
        for (int i = 0; i < N; i++)
        {
            testMap.put(keys[i], i);
            int keysInserted = i + 1; // Num of keys inserted so far
            if (keysInserted % 1000 == 0) // Prints the contents of one row every 1000 inserts
            {
                // Prints "keysInserted, totalBuckets, loadFactor, longestChain"
                out << keysInserted << ", " << testMap.bucketCount() << ", " << testMap.loadFactor() << ", " << testMap.longestChain() << "\n";
            }
        }
    }

    // E2: Hash quality. For both weakHash and HashMap<int>::hashString,
    // place all N keys into 65536 buckets (index = hash % 65536) WITHOUT
    // using the HashMap class, then count how many buckets have each chain
    // length. Write one row per (hash, chain_length) pair that occurs.
    {
        std::ofstream out("hash_quality.csv");
        out << "hash,chain_length,bucket_count\n";   // hash is "weak" or "mine"
        //
        int numBuckets = 65536;

        // weakHash
        std::vector<int> weakHashChains(numBuckets, 0); //
        // Calculates how many keys are in each bucket
        for (const std::string& key: keys)
        {
            std::size_t hash = weakHash(key) % numBuckets;
            weakHashChains[hash]++;
        }
        // Finds the longest chain
        int weakHashMax = 0;
        for (int num: weakHashChains)
        {
            if (num > weakHashMax)
            {
                weakHashMax = num;
            }
        }
        // Uses the longest chain of weakHash to find each bucket that has exactly num keys
        // EX: If there are 3 keys in weakHashChains[0] and in weakHashChains[1], weakHashNumBuckets[3] = 2;
        std::vector<int>weakHashNumBuckets(weakHashMax + 1, 0);
        for (int num: weakHashChains)
        {
            weakHashNumBuckets[num]++;
        }
        // Prints an amount of keys and how many buckets have that amount of keys
        // If a buckets has no keys, it is skipped over
        for (int i = 0; i < weakHashMax; i++)
        {
            if (weakHashNumBuckets[i] > 0)
            {
                out << "weakHash: " << i << ", " << weakHashNumBuckets[i] << '\n';
            }
        }

        // Hash Map
        std::vector<int> hashMapChains(numBuckets, 0);
        // Calculates how many keys are in each bucket
        for (const std:: string& key: keys)
        {
            hashMapChains[HashMap<int>::hashString(key) % numBuckets]++;
        }
        // Finds the longest chain
        int hashMapMax = 0;
        for (int num: hashMapChains)
        {
            if (num > hashMapMax)
            {
                hashMapMax = num;
            }
        }
        // Uses the longest chain of weakHash to find each bucket that has exactly num keys
        std::vector<int> hashMapNumBuckets(hashMapMax + 1, 0);
        for (int num: hashMapChains)
        {
            hashMapNumBuckets[num]++;
        }
        // Prints an amount of keys and how many buckets have that amount of keys
        // If a buckets has no keys, it is skipped over
        for (int i = 0; i <= hashMapMax; i++)
        {
            if (hashMapNumBuckets[i] > 0)
            {
                out << "hashMap: " << i << ", " << hashMapNumBuckets[i] << '\n';
            }
        }
    }

    // E3: Tree height. For n = 2^10, 2^11, ..., 2^17, build a TreeMap<int,int>
    // from keys 0..n-1 inserted (a) in ascending order and (b) in the order
    // given by shuffledInts(seed, n).
    {
        std::ofstream out("tree_height.csv");
        out << "n,order,height,log2_n,bound_2log2_n_plus_1\n";  // order is "sorted" or "random"
        //
        for (int i = 10; i <= 17; i++)
        {
            int n = pow(2, i); // Represents 2^i
            double logn = log2(n); // Minimum height of a perfect binary tree
            double maxHeight = 2.0 * log2(n * 1.0); // Maximum height a tree can have

            // a. ascending order
            TreeMap<int, int> sortTree;
            for (int j = 0; j < n; j++)
            {
                sortTree.put(j, j);
            }
            // Prints "n, sorted: height, height of perfect tree, max height of tree"
            out << n << ", sorted: " << ", " << sortTree.height() << ", " << logn << ", " << maxHeight << "\n";

            // b. random order using shuffledInts(seed, n);
            TreeMap<int, int> randTree;
            std::vector<int> shuffleOrder = shuffledInts(seed, n); // Creates a vector of the values of n in a shuffled order
            // Adds each item from shuffleOrder into randTree
            for (int j = 0; j < shuffleOrder.size(); j++)
            {
                randTree.put(shuffleOrder[j], shuffleOrder[j]);
            }
            // Prints "n, random: height, height of perfect tree, max height of tree"
            out << n << ", random: " << ", " << randTree.height() << ", " << logn << ", " << maxHeight << "\n";
        }
    }

    // E4: Timing. Using the N string keys, time (a) putting every key and
    // (b) getting every key, for HashMap<int> and TreeMap<std::string,int>.
    // Repeat each measurement 3 times and report the median.
    {
        std::ofstream out("timing.csv");
        out << "structure,operation,n,median_seconds\n";  // structure is "hash" or "tree"; operation is "put" or "get"
        //

        // Hash Map
        std::vector<double> putHash, getHash;

        // Runs each time measurement 3 times
        for (int i = 0; i < 3; i++)
        {
            HashMap<int> testHash; // Initialized in loop so it is empty at the start of each loop

            // a. Putting every key into Hash Map
            putHash.push_back(timeIt([&]
            {
                for (int j = 0; j < N; j++)
                {
                    testHash.put(keys[j], j);
                }
            }));

            // b. Getting every key from Hash Map
            getHash.push_back(timeIt([&]
            {
                int num = 0;
                for (const std::string& key: keys)
                {
                    num += testHash.get(key).value_or(0);
                }
            }));
        }

        // Sorts the items in both vectors so that grabbing the median is easier
        std::sort(putHash.begin(), putHash.end());
        std::sort(getHash.begin(), getHash.end());

        out << "Hash Map" << "\n";
        out << " put: " << ", " << N << ", " << putHash[1] << "\n";
        out << " get: " << ", " << N << ", " << getHash[1] << "\n";

        // b. Tree Map
        std::vector<double> putTree, getTree;

        // Runs each time measurement 3 times
        for (int i = 0; i < 3; i++)
        {
            TreeMap<std::string, int> testTree; // Initialized in loop so it is empty at the start of each loop

            // a. Putting every key into the Tree Map
            putTree.push_back(timeIt([&]
            {
                for (int j = 0; j < N; j++)
                {
                    testTree.put(keys[j], j);
                }
            }));

            // b. Getting every key into the Tree Map
            getTree.push_back(timeIt([&]
            {
                int num = 0;
                for (const std::string& key: keys)
                {
                    num += testTree.get(key).value_or(0);
                }
            }));
        }

        // Sorts the items in both vectors so that grabbing the median is easier
        std::sort(putTree.begin(), putTree.end());
        std::sort(getTree.begin(), getTree.end());

        out << "Tree Map" << "\n";
        out << " put: " << "\n" << N << "\n" << putTree[1] << "\n";
        out << " get: " << "\n" << N << "\n" << getTree[1] << "\n";

    }

    std::cout << "Wrote hash_growth.csv, hash_quality.csv, tree_height.csv, timing.csv\n";
    return 0;
}
