#include <iostream>
#include <fstream>

int main() {
    std::fstream file {"4a.txt", std::ios::in};
    std::string line, tmp_line;

    while(std::getline(file, tmp_line)) {
        line += tmp_line;
    }

    const int num_chars = static_cast<int>(line.size());

    int k = 1;
    for (; k <= num_chars; k++) {
        std::vector<char> window(k, '?');
        bool fail = false;
        const int num_subdivisions = num_chars / k;
        for (int i = 0; i < num_subdivisions + 1; i++) {
            for (int j = 0; j < k; j++) {
                char above = window[j];
                char below = ((i * k + j) < num_chars) ? line[i * k + j] : '?';

                if (above != below && !(above == '?' || below == '?')) {
                    fail = true;
                    break;
                }
                
                if (below != '?') window[j] = below;
            }

            if (fail) break;
        }
        
        if (!fail || k == num_chars) {
            printf("k = %d\n", k);
            break;
        }
    }

    return 0;
}