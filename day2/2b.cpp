#include <fstream>
#include <iostream>
#include <unordered_map>

using FreqTable = std::unordered_map<char, int>;

int main() {
    constexpr int N = 6;
    // does this init to zero?
    std::array<std::array<int, N>, N> cost{};
    for (int src = 0; src < N; src++) {
        for (int dst = 0; dst < N; dst++) {
            int dist = (dst - src + N) % N;
            if (dist == 0) {
                cost[src][dst] = N;
            }
            else {
                cost[src][dst] = dist;
            }
        }
    }

    // now we need a map of 'r' -> 0, 'o' -> 1, 'y' -> 2...
    const std::unordered_map<char, int> mappings{{'r', 0}, {'o', 1}, {'y', 2},
                                                 {'g', 3}, {'b', 4}, {'v', 5}};
    const std::unordered_map<int, char> rev_mappings{
        {0, 'r'}, {1, 'o'}, {2, 'y'}, {3, 'g'}, {4, 'b'}, {5, 'v'}};
    // now we need to read only open the file
    std::fstream file{"d2.txt", std::ios::in};
    // seek, push forward, retrieve char until end of file
    if (!file) {
        printf("no file found!\n");
    }

    file.seekg(0, file.end);
    std::size_t length = file.tellg();
    file.seekg(0, file.beg);

    FreqTable freq{};
    long long total_dist = 0;
    char cur_src = 'r';
    char cur_dst;
    while (file.get(cur_dst)) {
        freq[cur_dst]++;
    }

    std::vector<char> new_input;
    new_input.reserve(length);
    // iterate 'r'*freq[mappings['r']] times, then 'r'->'o')
    for (char ch : "rvbgyo") {
        for (int i = 0; i < freq[ch]; i++) {
            new_input.push_back(ch);
        }
    }

    cur_src = 'r';
    for (char cur_dst : new_input) {
        int src_idx = mappings.at(cur_src);
        int dst_idx = mappings.at(cur_dst);

        total_dist += static_cast<long long>(cost[src_idx][dst_idx]);
        cur_src = cur_dst;
    }

    printf("total = %lld\n", total_dist);

    file.close();
}