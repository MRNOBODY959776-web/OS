#include <iostream>
#include <vector>
#include <unordered_set>
#include <unordered_map>
using namespace std;

// ---------------- FIFO ----------------
int FIFO(vector<int> pages, int capacity) {
    unordered_set<int> s;
    vector<int> queue;
    int page_faults = 0;

    for (int page : pages) {
        if (s.find(page) == s.end()) {
            page_faults++;

            if (s.size() == capacity) {
                int oldest = queue.front();
                queue.erase(queue.begin());
                s.erase(oldest);
            }

            s.insert(page);
            queue.push_back(page);
        }
    }
    return page_faults;
}

// ---------------- LRU ----------------
int LRU(vector<int> pages, int capacity) {
    unordered_set<int> s;
    unordered_map<int, int> indexes;
    int page_faults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];

        if (s.find(page) == s.end()) {
            page_faults++;

            if (s.size() == capacity) {
                int lru = pages[0], min_index = i;
                for (auto p : s) {
                    if (indexes[p] < min_index) {
                        min_index = indexes[p];
                        lru = p;
                    }
                }
                s.erase(lru);
            }
            s.insert(page);
        }

        indexes[page] = i;
    }
    return page_faults;
}

// ---------------- Optimal ----------------
int Optimal(vector<int> pages, int capacity) {
    unordered_set<int> s;
    int page_faults = 0;

    for (int i = 0; i < pages.size(); i++) {
        int page = pages[i];

        if (s.find(page) == s.end()) {
            page_faults++;

            if (s.size() == capacity) {
                int farthest = i, page_to_remove = -1;

                for (int p : s) {
                    int j;
                    for (j = i + 1; j < pages.size(); j++) {
                        if (p == pages[j]) break;
                    }

                    if (j == pages.size()) {
                        page_to_remove = p;
                        break;
                    }

                    if (j > farthest) {
                        farthest = j;
                        page_to_remove = p;
                    }
                }

                s.erase(page_to_remove);
            }
            s.insert(page);
        }
    }
    return page_faults;
}

// ---------------- MAIN ----------------
int main() {
    vector<int> pages = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3};
    int capacity = 3;

    cout << "FIFO Page Faults: " << FIFO(pages, capacity) << endl;
    cout << "LRU Page Faults: " << LRU(pages, capacity) << endl;
    cout << "Optimal Page Faults: " << Optimal(pages, capacity) << endl;

    return 0;
}