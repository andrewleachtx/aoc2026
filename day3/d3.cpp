#include <algorithm>
#include <fstream>

/*
    this is brute force, but we can do

    for corner_gap in [0, min(height, width) - 2]:
        for y in range(HEIGHT):
            for x in range(WIDTH):
                TL = (x, y)
                TR = (x + corner_gap + 1, y)
                BL = (x, y + corner_gap + 1)
                BR = (x + corner_gap + 1, y + corner_gap + 1)

                if all(grid[TL], grid[TR], grid[BL], grid[BR]):
                    square_ct++
        
    return square_ct
*/

struct Coord {
    std::size_t x;
    std::size_t y;
};

int main() {
    std::fstream file("./d3.txt", std::ios::in);

    std::vector<std::vector<char>> input;

    char ch;
    std::vector<char> line;
    while (file.get(ch)) {
        if (ch == '\n') {
            input.push_back(line);
            line.clear();
        }
        else {
            line.push_back(ch);
        }
    }
    if (!line.empty()) input.push_back(line);

    auto access = [&input](Coord coordinate) {
        return input[coordinate.y][coordinate.x];
    };

    long long square_ct = 0;
    const std::size_t height{input.size()}, width{input[0].size()};
    for (std::size_t gap = 1; gap < height; gap++) {
        for (std::size_t y = 0; y + gap < height; y++) {
            for (std::size_t x = 0; x + gap < width; x++) {
                Coord tl {.x=x, .y=y};
                Coord tr {.x=x + gap,.y=y};
                Coord bl {.x=x, .y=y + gap};
                Coord br {.x=x + gap, .y=y + gap};

                if (access(tl) == '#' && access(tr) == '#' && access(bl) == '#' && access(br) == '#') square_ct++;
            }
        }
    }

    printf("square count !!! = %lld\n", square_ct);
}