/*
    Starting at VAL=0

    [9]    -> appends 9 to VAL unless VAL == 0, in which VAL becomes 9
    [*9]   -> multiplies VAL by 9
    [/2]   -> divides by two (floor, so default division here)
    [1->9] -> replace all instances of 1 to 9
    [oct]  -> replaces the displayed value with octal representation
    [bksp] -> pop_back on rightmost of VAL; 67 -> 6; 6->0

    [bksp] [2] [9] [0->4] [*9] [/2] [oct] [*6] [1->9]

    find all unique numbers which can be generated in three presses and sum them
    
    given 9 buttons, repeats allowed, you have 9 * 9 * 9 possible sequences

    simulate all of them
*/
#include <cassert>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_set>
#include <numeric>

long long apply_input(const std::string& input, long long& val) {
    if (input == "[bksp]") {
        val /= 10;
    }
    else if (input == "[2]") {
        val *= 10;
        val += 2;
    }
    else if (input == "[9]") {
        val *= 10;
        val += 9;
    }
    else if (input == "[0->4]") {
        std::string string_val = std::to_string(val);
        for (char& c : string_val) {
            if (c == '0')
                c = '4';
        }
        val = std::stoll(string_val);
    }
    else if (input == "[*9]") {
        val *= 9;
    }
    else if (input == "[/2]") {
        val /= 2;
    }
    else if (input == "[oct]") {
        std::ostringstream oss;
        oss << std::oct << val;
        val = std::stoull(oss.str());
    }
    else if (input == "[*6]") {
        val *= 6;
    }
    else if (input == "[1->9]") {
        std::string string_val = std::to_string(val);
        for (char& c : string_val) {
            if (c == '1')
                c = '9';
        }
        val = std::stoll(string_val);
    }

    return val;
}

void permute(const std::vector<std::string>& buttons,
             std::vector<std::vector<std::size_t>>& all_trios,
             std::vector<std::size_t>& cur_trio, int tries_left = 3) {
    if (tries_left == 0) {
        assert(cur_trio.size() == 3 && "size not 3!");
        all_trios.push_back(std::vector<std::size_t>(cur_trio));
        return;
    }

    for (std::size_t i = 0; i < buttons.size(); i++) {
        // use this button
        cur_trio.push_back(i);
        permute(buttons, all_trios, cur_trio, tries_left - 1);
        // dont use this button
        cur_trio.pop_back();
    }
}

int main() {
    std::fstream file{"5a.txt", std::ios::in};
    std::vector<std::string> buttons;

    std::string button;
    while (file >> button)
        buttons.push_back(button);

    std::vector<long long> possible_values;
    possible_values.reserve(9 * 9 * 9);

    // do permutation stuff, todo think decision tree.. can either "include"
    // or "not include" the cur index
    std::vector<std::vector<std::size_t>> trios;
    std::vector<std::size_t> cur_trios;
    permute(buttons, trios, cur_trios);

    assert(trios.size() == 729 && "cur_trios.size() != 729!");

    std::unordered_set<long long> unique_vals;
    for (auto& trio : trios) {
        long long val = 0;

        for (auto idx : trio) {
            apply_input(buttons[idx], val);
        }

        unique_vals.insert(val);
    }

    // for (auto v : unique_vals) {
    //     printf("v = %lld\n", v);
    //     printf("size = %zu\n", trios.size());
    // }

    printf("total = %lld\n", std::accumulate(unique_vals.begin(), unique_vals.end(), 0ll));
}