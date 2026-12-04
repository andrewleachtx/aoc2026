#include <cstdlib>
#include <iostream>
#include <fstream>
#include <queue>
#include <string>
#include <unordered_map>

using Id = int;
using Freq = int;
using Entry = std::pair<Id, Freq>;

int main() {
    auto file = std::fstream("d1_inputs.txt", std::ios::in);
    if (!file) {
        printf("failed to open!\n");
        return 1;
    }

    std::unordered_map<int, int> freq;
    std::string line;
    while (std::getline(file, line)) {
        int id = std::stoi(line);
        freq[id]++;
    }

    // for a comparator comp(a, b) == true, a has "less" priority.
    // if a < b is true, a is both lesser priority and smaller, making a maxheap as b is ordered before it.
    // if a > b is true, a is both lesser priority and larger, making a minheap as b is ordered before it.
    // but for std::sort, and std::map, it is increasing order, and std::less by default - this is because cmp(a, b) generally means a comes before b
    std::priority_queue<
        Entry, std::vector<Entry>,
        decltype([](const Entry& a, const Entry& b) { return a.second > b.second; })
    > pq;

    for (const auto& [key, val] : freq) {
        pq.push({key, val});
    }

    long long product = 1;
    for (std::size_t i = 0; i < 3 && !pq.empty(); i++) {
        Entry e = pq.top();
        product *= e.first;
        pq.pop();
    }

    printf("product = %lld\n", product);
}