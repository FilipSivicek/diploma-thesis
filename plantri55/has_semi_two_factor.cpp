#include <iostream>
#include <unordered_set>
#include <vector>

using namespace std;
#include "utils.h"

/*
@param curr current vertex that is being processed
@param curr_length length of current path that is being processed. Is here to prevent from paths of length 1 to be counted as cycles.
@param start starting vertex of current path
@param n total number of vertices in this gadget (ends of half edges are represented as vertices)
@param need_to_cover vertices, which needs to be covered by semi-two cycle 
@param not_covered_count number of vertices which need to covered by semi-two cycle but are not yet covered
@param mask mask of visited vertices. Used to indicate unavailable vertices for paths, which leave some of the
half edges not covered
@param list adjacency list
@param colours colours of the vertices - 0 for white and cube, 1 for black. Cube needs to be covered (it needs to be included in need_to_cover)
@param colour_count counts total parities of visited vertices for current path

@return true if there exists semi-two cycle covering all black and cube vertices
*/
bool has_semi_two_factor(int curr, int curr_length, int start, int n, unordered_set<int> &need_to_cover, int not_covered_count, 
    long long int mask, AdjList &list, vector<int> &colours, int colour_count){
    mask |= (1 << curr);
    colour_count += colours[curr];
    not_covered_count -= need_to_cover.contains(curr);

    for (auto v: list.list[curr]){
        if (v == start){
            if (curr_length > 1 && colour_count % 2 == 0){
                if (not_covered_count == 0){
                    return true;
                }
                else {
                    for (auto next_start: need_to_cover){
                        if (!(mask & (1 << next_start))){
                            if (has_semi_two_factor(next_start, 0, next_start, n, need_to_cover, not_covered_count, mask, list, colours, 0)){
                                return true;
                            }
                        }
                    }
                }
            }
        }
        if (!(mask & (1 << v))){
            if(has_semi_two_factor(v, curr_length + 1, start, n, need_to_cover, not_covered_count, mask, list, colours, colour_count)){
                return true;
            }
        }
    }

    return false;
}