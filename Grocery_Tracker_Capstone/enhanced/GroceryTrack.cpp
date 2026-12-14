/*
 * CS-210 Project Three: Corner Grocer Item Tracking
 * Author: Nigar Babayeva
 * Original Date: 2/22/2026
 *
 * Enhanced for CS-499: Computer Science Capstone
 * Category: Algorithms and Data Structures
 *
 * Enhancements:
 * 1. Hash-based frequency lookup
 * 2. Trie-based prefix searching
 * 3. Heap-based Top-K ranking
 * 4. Frequency-based sorting
 * 5. Algorithm performance benchmarking
 * 6. Automated correctness testing
 * 7. Improved input validation
 */

#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <unordered_map>
#include <vector>
#include <queue>
#include <algorithm>
#include <chrono>
#include <memory>
#include <limits>
#include <cctype>
#include <iomanip>
#include <sstream>
#include <random>
#include <utility>

using namespace std;

// Convert strings to lowercase safely.
string ToLower(string word) {
    for (char& character : word) {
        character = static_cast<char>(
            tolower(static_cast<unsigned char>(character))
            );
    }

    return word;
}

// Trie data structure for efficient prefix searching.
class Trie {
private:

    struct TrieNode {
        map<char, unique_ptr<TrieNode>> children;
        bool isWord = false;
    };

    TrieNode root;

    // Recursively collect words below a prefix.
    void CollectWords(
        const TrieNode* node,
        string& current,
        vector<string>& results
    ) const {

        if (node->isWord) {
            results.push_back(current);
        }

        for (const auto& child : node->children) {
            current.push_back(child.first);

            CollectWords(
                child.second.get(),
                current,
                results
            );

            current.pop_back();
        }
    }

public:

    void Clear() {
        root.children.clear();
        root.isWord = false;
    }

    // Insert a grocery item into the trie.
    void Insert(const string& word) {
        TrieNode* current = &root;

        for (char character : word) {

            if (current->children.count(character) == 0) {
                current->children[character] =
                    unique_ptr<TrieNode>(new TrieNode());
            }

            current =
                current->children[character].get();
        }

        current->isWord = true;
    }

    // Find all words beginning with a prefix.
    vector<string> SearchPrefix(string prefix) const {

        prefix = ToLower(prefix);

        const TrieNode* current = &root;

        for (char character : prefix) {

            auto it = current->children.find(character);

            if (it == current->children.end()) {
                return {};
            }

            current = it->second.get();
        }

        vector<string> results;

        CollectWords(current, prefix, results);

        return results;
    }
};

// Main grocery tracking class.
class GroceryTracker {
private:

    // Ordered map preserves alphabetical output.
    map<string, int> itemFrequency;

    // Hash table supports average O(1) lookup.
    unordered_map<string, int> hashFrequency;

    // Trie supports prefix-based searches.
    Trie itemTrie;

    string inputFileName;
    string backupFileName;

    typedef pair<string, int> Item;

    // Higher frequencies rank first.
    // Alphabetical order resolves frequency ties.
    static bool BetterRank(
        const Item& first,
        const Item& second
    ) {

        if (first.second != second.second) {
            return first.second > second.second;
        }

        return first.first < second.first;
    }

    // Comparator keeps the worst-ranked item
    // at the top of the priority queue.
    struct HeapComparator {

        bool operator()(
            const Item& first,
            const Item& second
            ) const {

            return BetterRank(first, second);
        }
    };

    // Generic lookup benchmark for either map type.
    template <typename Container>
    static double MeasureLookup(
        const Container& container,
        const vector<string>& queries,
        long long& checksum
    ) {

        checksum = 0;

        auto start = chrono::steady_clock::now();

        for (const string& query : queries) {

            auto it = container.find(query);

            if (it != container.end()) {
                checksum += it->second;
            }
        }

        auto end = chrono::steady_clock::now();

        return chrono::duration<double, milli>(
            end - start
        ).count();
    }

public:

    GroceryTracker(
        string inputFile,
        string backupFile
    ) :
        inputFileName(inputFile),
        backupFileName(backupFile) {
    }

    // Insert or update a grocery item.
    void AddItem(string item) {

        item = ToLower(item);

        if (item.empty()) {
            return;
        }

        // Insert into trie only for new items.
        if (hashFrequency.find(item) ==
            hashFrequency.end()) {

            itemTrie.Insert(item);
        }

        ++itemFrequency[item];
        ++hashFrequency[item];
    }

    // Load grocery records from the input file.
    bool LoadData() {

        ifstream inFS(inputFileName);

        if (!inFS.is_open()) {

            cout << "ERROR: Could not open input file: "
                << inputFileName << endl;

            return false;
        }

        // Read records before replacing existing data.
        vector<string> records;
        string item;

        while (inFS >> item) {
            records.push_back(item);
        }

        if (inFS.bad() || !inFS.eof()) {

            cout << "ERROR: Failed while reading input file."
                << endl;

            return false;
        }

        if (records.empty()) {

            cout << "ERROR: Input file contains no grocery records."
                << endl;

            return false;
        }

        itemFrequency.clear();
        hashFrequency.clear();
        itemTrie.Clear();

        for (const string& record : records) {
            AddItem(record);
        }

        cout << "Successfully loaded "
            << records.size()
            << " grocery records." << endl;

        cout << "Unique grocery items: "
            << hashFrequency.size() << endl;

        return true;
    }

    // Write the original alphabetical backup file.
    bool WriteBackupFile() const {

        ofstream outFS(backupFileName);

        if (!outFS.is_open()) {

            cout << "ERROR: Could not create backup file."
                << endl;

            return false;
        }

        for (const auto& item : itemFrequency) {

            outFS << item.first << " "
                << item.second << '\n';
        }

        outFS.close();

        if (!outFS) {

            cout << "ERROR: Failed to write backup file."
                << endl;

            return false;
        }

        return true;
    }

    // Hash table lookup.
    // Average: O(1), worst case: O(n).
    int GetFrequency(string item) const {

        item = ToLower(item);

        auto it = hashFrequency.find(item);

        if (it != hashFrequency.end()) {
            return it->second;
        }

        return 0;
    }

    // Ordered map lookup.
    // Time complexity: O(log n).
    int GetMapFrequency(string item) const {

        item = ToLower(item);

        auto it = itemFrequency.find(item);

        if (it != itemFrequency.end()) {
            return it->second;
        }

        return 0;
    }

    // Original alphabetical frequency display.
    void PrintAllFrequencies() const {

        cout << "\n--- Alphabetical Item Frequencies ---\n";

        for (const auto& item : itemFrequency) {

            cout << left << setw(20)
                << item.first
                << item.second << endl;
        }
    }

    // Original histogram functionality.
    void PrintHistogram() const {

        cout << "\n--- Grocery Histogram ---\n";

        for (const auto& item : itemFrequency) {

            cout << left << setw(20)
                << item.first;

            // Limit displayed bars for large frequencies.
            int displayed = min(item.second, 60);

            for (int i = 0; i < displayed; ++i) {
                cout << "*";
            }

            if (item.second > 60) {
                cout << "...";
            }

            cout << " (" << item.second << ")\n";
        }
    }

    // Trie-based prefix search.
    vector<string> FindPrefix(string prefix) const {

        return itemTrie.SearchPrefix(prefix);
    }

    void PrintPrefixResults(string prefix) const {

        vector<string> results = FindPrefix(prefix);

        if (results.empty()) {

            cout << "No grocery items match that prefix."
                << endl;

            return;
        }

        cout << "\n--- Prefix Search Results ---\n";

        for (const string& item : results) {

            cout << left << setw(20)
                << item
                << GetFrequency(item)
                << endl;
        }

        cout << "Matching items: "
            << results.size() << endl;
    }

    // Top-K ranking using a bounded priority queue.
    // Time complexity: O(n log k) for k >= 2.
    // Additional space complexity: O(k).
    vector<Item> GetTopK(int k) const {

        vector<Item> results;

        if (k <= 0) {
            return results;
        }

        priority_queue<
            Item,
            vector<Item>,
            HeapComparator
        > heap;

        for (const auto& item : hashFrequency) {

            Item candidate(item.first, item.second);

            if (heap.size() < static_cast<size_t>(k)) {

                heap.push(candidate);
            }

            else if (BetterRank(candidate, heap.top())) {

                heap.pop();
                heap.push(candidate);
            }
        }

        while (!heap.empty()) {

            results.push_back(heap.top());
            heap.pop();
        }

        sort(
            results.begin(),
            results.end(),
            BetterRank
        );

        return results;
    }

    void PrintTopK(int k) const {

        vector<Item> results = GetTopK(k);

        cout << "\n--- Top Grocery Items ---\n";

        int rank = 1;

        for (const auto& item : results) {

            cout << rank++ << ". "
                << left << setw(20)
                << item.first
                << item.second << endl;
        }
    }

    // Full frequency sorting.
    // Time complexity: O(n log n).
    vector<Item> GetSortedItems() const {

        vector<Item> results;

        for (const auto& item : hashFrequency) {

            results.push_back(
                Item(item.first, item.second)
            );
        }

        sort(
            results.begin(),
            results.end(),
            BetterRank
        );

        return results;
    }

    void PrintSortedItems() const {

        vector<Item> results = GetSortedItems();

        cout << "\n--- Items Ranked by Frequency ---\n";

        for (const auto& item : results) {

            cout << left << setw(20)
                << item.first
                << item.second << endl;
        }
    }

    // Compare ordered map and hash table performance
    // using reproducible synthetic datasets.
    void RunBenchmarks() const {

        cout << "\n====== Algorithm Benchmarks ======\n";

        cout << "Comparing ordered map and hash table.\n";
        cout << "Each dataset uses distinct synthetic keys.\n";
        cout << "Each trial performs 100,000 lookups.\n";
        cout << "Queries include existing and missing keys.\n\n";

        vector<int> datasetSizes = {
            100,
            1000,
            10000,
            100000,
            1000000
        };

        const int queryCount = 100000;
        const int trials = 3;

        mt19937 generator(499);

        cout << left
            << setw(14) << "Unique Items"
            << setw(16) << "Map (ms)"
            << setw(16) << "Hash (ms)"
            << setw(14) << "Speedup"
            << "Verified\n";

        cout << string(72, '-') << endl;

        for (int size : datasetSizes) {

            map<string, int> orderedData;
            unordered_map<string, int> hashedData;

            hashedData.reserve(size);

            // Construct identical datasets.
            for (int i = 0; i < size; ++i) {

                string key = "item_" + to_string(i);
                int frequency = (i % 100) + 1;

                orderedData[key] = frequency;
                hashedData[key] = frequency;
            }

            vector<string> queries;
            queries.reserve(queryCount);

            uniform_int_distribution<int>
                distribution(0, size - 1);

            // Every fifth query is intentionally missing.
            for (int i = 0; i < queryCount; ++i) {

                if (i % 5 == 0) {

                    queries.push_back(
                        "missing_" + to_string(i)
                    );
                }

                else {

                    queries.push_back(
                        "item_" +
                        to_string(distribution(generator))
                    );
                }
            }

            double mapTotal = 0.0;
            double hashTotal = 0.0;

            bool verified = true;

            for (int trial = 0; trial < trials; ++trial) {

                long long mapChecksum = 0;
                long long hashChecksum = 0;

                // Alternate measurement order to reduce bias.
                if (trial % 2 == 0) {

                    mapTotal += MeasureLookup(
                        orderedData,
                        queries,
                        mapChecksum
                    );

                    hashTotal += MeasureLookup(
                        hashedData,
                        queries,
                        hashChecksum
                    );
                }

                else {

                    hashTotal += MeasureLookup(
                        hashedData,
                        queries,
                        hashChecksum
                    );

                    mapTotal += MeasureLookup(
                        orderedData,
                        queries,
                        mapChecksum
                    );
                }

                if (mapChecksum != hashChecksum) {
                    verified = false;
                }
            }

            double mapAverage = mapTotal / trials;
            double hashAverage = hashTotal / trials;

            double speedup = 0.0;

            if (hashAverage > 0.0) {
                speedup = mapAverage / hashAverage;
            }

            cout << fixed << setprecision(3)
                << left
                << setw(14) << size
                << setw(16) << mapAverage
                << setw(16) << hashAverage
                << setw(14) << speedup
                << (verified ? "YES" : "NO")
                << endl;
        }

        cout << "\n--- Complexity Analysis ---\n";

        cout << "Ordered map lookup: O(log n)\n";
        cout << "Hash lookup: O(1) average, O(n) worst case\n";
        cout << "Full frequency sorting: O(n log n)\n";
        cout << "Top-K heap selection: O(n log k), k >= 2\n";

        cout << "\n--- Design Trade-offs ---\n";

        cout << "Ordered maps preserve alphabetical order.\n";
        cout << "Hash tables provide efficient average lookup.\n";
        cout << "Maintaining both structures increases memory use.\n";
        cout << "Tries require additional memory for prefix searches.\n";
        cout << "A bounded heap avoids sorting every item for small K.\n";

        cout << "\nBenchmark results depend on hardware, "
            << "compiler settings and dataset characteristics.\n";

        cout << "Dataset construction time is excluded.\n";

        cout << defaultfloat;
    }

    // Automated tests use an independent dataset.
    void RunTests() const {

        GroceryTracker testTracker("", "");

        testTracker.AddItem("Apple");
        testTracker.AddItem("APPLE");
        testTracker.AddItem("Apple");
        testTracker.AddItem("Apricot");
        testTracker.AddItem("Apricot");
        testTracker.AddItem("Banana");
        testTracker.AddItem("Banana");
        testTracker.AddItem("Spinach");

        int passed = 0;
        int total = 0;

        auto Check = [&](bool condition, string name) {

            ++total;

            if (condition) {

                ++passed;
                cout << "[PASS] " << name << endl;
            }

            else {

                cout << "[FAIL] " << name << endl;
            }
            };

        cout << "\n====== Automated Tests ======\n";

        Check(
            testTracker.GetFrequency("apple") == 3,
            "Correct frequency counting"
        );

        Check(
            testTracker.GetFrequency("APPLE") == 3,
            "Case-insensitive lookup"
        );

        Check(
            testTracker.GetFrequency("unknown") == 0,
            "Missing item lookup"
        );

        Check(
            testTracker.GetFrequency("banana") ==
            testTracker.GetMapFrequency("banana"),
            "Map and hash table consistency"
        );

        vector<string> prefixResults =
            testTracker.FindPrefix("AP");

        Check(
            prefixResults ==
            vector<string>{"apple", "apricot"},
            "Trie prefix search and alphabetical order"
        );

        Check(
            testTracker.FindPrefix("xyz").empty(),
            "Trie search with no matches"
        );

        vector<Item> topItems =
            testTracker.GetTopK(2);

        Check(
            topItems ==
            vector<Item>{
                {"apple", 3},
                { "apricot", 2 }
        },
            "Top-K heap ranking and tie handling"
        );

        Check(
            testTracker.GetTopK(0).empty(),
            "Invalid Top-K request"
        );

        Check(
            testTracker.GetTopK(100).size() == 4,
            "Top-K request larger than dataset"
        );

        vector<Item> sortedItems =
            testTracker.GetSortedItems();

        Check(
            sortedItems ==
            vector<Item>{
                {"apple", 3},
                { "apricot", 2 },
                { "banana", 2 },
                { "spinach", 1 }
        },
            "Complete frequency sorting"
        );

        Check(
            testTracker.GetTopK(4) == sortedItems,
            "Heap and full-sort ranking consistency"
        );

        GroceryTracker emptyTracker("", "");

        Check(
            emptyTracker.GetTopK(5).empty(),
            "Empty dataset handling"
        );

        cout << "\nTest results: "
            << passed << "/" << total
            << " passed." << endl;

        if (passed == total) {

            cout << "All automated tests passed."
                << endl;
        }

        else {

            cout << "One or more tests failed."
                << endl;
        }
    }
};

// Display the enhanced menu.
void PrintMenu() {

    cout << "\n====== GroceryTrack Enhanced Menu ======\n";

    cout << "1. Look up an item frequency\n";
    cout << "2. Print all item frequencies\n";
    cout << "3. Print histogram\n";
    cout << "4. Search items by prefix (Trie)\n";
    cout << "5. Display Top-K items (Heap)\n";
    cout << "6. Sort items by frequency\n";
    cout << "7. Run algorithm benchmarks\n";
    cout << "8. Run automated tests\n";
    cout << "9. Exit\n";

    cout << "========================================\n";
}

// Validate complete integer input.
int ReadInteger(
    const string& prompt,
    int minimum,
    int maximum
) {

    string input;

    while (true) {

        cout << prompt;

        if (!getline(cin, input)) {
            return -1;
        }

        stringstream parser(input);

        int number;
        char extra;

        if ((parser >> number) &&
            !(parser >> extra) &&
            number >= minimum &&
            number <= maximum) {

            return number;
        }

        cout << "Please enter a whole number from "
            << minimum << " to "
            << maximum << "." << endl;
    }
}

// Main application.
int main() {

    GroceryTracker tracker(
        "CS210_Project_Three_Input_File.txt",
        "frequency.dat"
    );

    if (!tracker.LoadData()) {

        cout << "Program cannot continue without the input file."
            << endl;

        return 1;
    }

    if (!tracker.WriteBackupFile()) {

        cout << "WARNING: Backup file could not be saved."
            << endl;
    }

    while (true) {

        PrintMenu();

        int choice = ReadInteger(
            "Enter your choice: ",
            1,
            9
        );

        if (choice == -1 || choice == 9) {

            cout << "Goodbye." << endl;
            break;
        }

        switch (choice) {

        case 1: {

            string item;

            cout << "Enter the item to look for: ";

            if (!getline(cin, item)) {
                return 0;
            }

            if (item.empty()) {

                cout << "Item name cannot be empty."
                    << endl;

                break;
            }

            cout << "Frequency: "
                << tracker.GetFrequency(item)
                << endl;

            break;
        }

        case 2:

            tracker.PrintAllFrequencies();
            break;

        case 3:

            tracker.PrintHistogram();
            break;

        case 4: {

            string prefix;

            cout << "Enter a grocery item prefix: ";

            if (!getline(cin, prefix)) {
                return 0;
            }

            if (prefix.empty()) {

                cout << "Prefix cannot be empty."
                    << endl;

                break;
            }

            tracker.PrintPrefixResults(prefix);
            break;
        }

        case 5: {

            int k = ReadInteger(
                "How many top items would you like? ",
                1,
                1000000
            );

            if (k == -1) {
                return 0;
            }

            tracker.PrintTopK(k);
            break;
        }

        case 6:

            tracker.PrintSortedItems();
            break;

        case 7:

            tracker.RunBenchmarks();
            break;

        case 8:

            tracker.RunTests();
            break;
        }
    }

    return 0;
}