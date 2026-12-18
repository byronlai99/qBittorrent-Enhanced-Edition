#include <cassert>
#include <vector>
#include "src/base/bittorrent/smartfileselection.h"
int main()
{
    auto check = [](std::vector<long long> sizes, std::vector<int> priorities, int ratio, std::vector<int> expected)
    {
        SmartFileSelection::apply(priorities, [&](int i) { return sizes[i]; }, 0, ratio);
        assert(priorities == expected);
    };
    check({2000,1850,650,50}, {1,1,1,1},65,{1,1,0,0});
    check({100,65,64}, {1,2,1},65,{1,2,0});
    check({1000,100,65}, {0,1,1},65,{0,1,1});
    check({100}, {1},65,{1});
    check({0,0}, {1,1},65,{1,1});
    check({100,100,99}, {1,1,1},100,{1,1,0});
    check({100,50}, {0,0},65,{0,0});
}
