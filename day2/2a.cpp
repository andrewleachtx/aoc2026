#include <fstream>
#include <iostream>

/*
    roygbvroygbv is the repeating path.

    r->r = 6
    r->o = 1
    r->y = 2
    r->g = 3
    r->b = 4
    r->v = 5

    o->o = 6

    cost[src][dst] can give u these (start with src='r')
*/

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

    // now we need to read only open the file
    std::fstream file{"d2.txt", std::ios::in};
    // seek, push forward, retrieve char until end of file
    if (!file) {
        printf("no file found!\n");
    }

    long long total_dist = 0;
    char cur_src = 'r';
    char cur_dst;
    while (file.get(cur_dst)) {
        int src_idx = mappings.at(cur_src);
        int dst_idx = mappings.at(cur_dst);

        total_dist += static_cast<long long>(cost[src_idx][dst_idx]);
        // printf("traveling %c->%c with total_dist=%lld\n", cur_src, cur_dst, total_dist);
        cur_src = cur_dst;
    }

    printf("total_dist = %lld\n", total_dist);
}