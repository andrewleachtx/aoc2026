/*
    rgbrgbrgbr - 3 (rgb)
    ?rv - 2 (vr)
    o??v???y - 5 (ovyvo)
    ??bg?v?? - 4 (bvbg)
    ??b????? - 1 (b)
    ??? - 1 (r/o/y/g/b/v)

    rrrrrrr (1)
    rrrrrro (2)
    ...
    can generate 6^6 possible orders with replacemnet if we had 6 long lines

    with open("4a.txt", 'r') as file:
        print(f"max = {max( [len(line) for line in file.readlines()] )}")
        print(f"lines = {len(file.readlines())}")

    tells me the max line of any input is 9, and 4056 lines. 6^9 * 4056 is pretty brutal

    ---
    you can start with the compressed version stripping '?'

    ??bg?v?? -> bgv
        - then brute force try bgvbgv ... see it fails at bg v (v != b) and then do one rotation (bgv->vbg)
            - vb g (g != b, do another rotation vbg->gvb)
            - gvbgv b (b != v, but if we do another rotation gvb -> bgv, we are back at bgv. in this case we must extend the constraint, the letter we would have needed is a 'b' so add b)
                - gvb -> gvbb
                - gvbb fails at gvb g (g != b) we can try to shift but no matter how we do, the b will always be somewhere adjacent
                - instead of rotating try different placements for inserted characters

    ---

    start with cur_substr=the full stripped of '?' string ''.join("??bg?v??".strip().split('?'))
        - ??b g?v ?? => bgv
        - so when you see a '?' at index 'idx' you know it belongs to cur_substr[idx % k] where k=len(cur_substr)
        - bgv fails on b, you know it must be a b there. however, because replacing v kills the last instance of a unique character, you must add a value
            - so you add b where v was, and shift v to the right (append and swap?)
            - bgbv
        - new window size: bgbv extends k=4 => ??bg ?v?? and bgbv fails on the first 'g', and we know it must be 'g'. but we cannot set 'v' to 'g' as it would eliminate.
            - so we could add a new color, but we can first try to shift k times and see if any shifts work for our full substring
            - bgbv fail, vbgb fail, bvbg succeeds

        ??b
        g?v
        ???

        ??bg
        ?v??

        bro

    find the smallest width stack which creates no collision as you fall down. if there is a collision, increase k and try again.
        - pad '?' to the end
*/

#include <iostream>
#include <fstream>

int main() {
    std::fstream file {"4a.txt", std::ios::in};
    std::string line;

    int total_ks = 0;
    while(std::getline(file, line)) {
        const int num_chars = static_cast<int>(line.size());

        int k = 1;
        for (; k <= num_chars; k++) {
            // attempt to vertically compact
            std::vector<char> window(k, '?');
            bool fail = false;
            
            // ??bg?v??
            // ??bg ?v?? ?i

            // ?rv
            // ?
            // ?
            // r
            // v
            /*
                ??
                ?r
                v?

                
                o??v???y

                o
                ?
                ?
                v
                ?
                ?
                ?
                y
            */
            const int num_subdivisions = num_chars / k;
            for (int i = 0; i < num_subdivisions + 1; i++) {
                for (int j = 0; j < k; j++) {
                    char above = window[j];
                    char below = ((i * k + j) < num_chars) ? line[i * k + j] : '?';
                    // printf("above = %c, below = %c\n", above, below);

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
            // printf("---\n");
        }

        total_ks += k;
    }

    printf("total_ks = %d\n", total_ks);
    return 0;
}