#pragma once
#include "../plantri.c"

#define FILTER possible_five_poles

static int possible_five_poles(int nbtot, int nbop, int doflip){
    long long int bp = 0;
    int total_bad = 0;
    for (int i = 0; i < nv; i++){
        if (degree[i] == 4){
            EDGE *e = firstedge[i];
            int four_neigh = 0;
            for(int j = 0; j < 4; j++){
                four_neigh += (degree[e->end] == 4);
                e = e->next;
            }
            if (four_neigh >= 1){
                bp |= (1 << i);
                total_bad += 1;
            }
        }
    }

    for (int i = 0; i < nv; i++){
        if (degree[i] == 5){
            int bad_places_covered = 0;
            int bp_copy = bp;
            EDGE *e = firstedge[i];
            for (int j = 0; j < 5; j++){
                if (bp_copy & (1 << e->end)){
                    bad_places_covered++;
                    bp_copy -= (1 << e->end);
                }
                e = e->next;
            }

            if (total_bad - bad_places_covered < 2){
                return TRUE;
            }

            if (total_bad - bad_places_covered == 2){
                int bad1 = -1;
                int bad2 = -1;
                for (int j = 0; j < nv; j++){
                    if (bp_copy & (1 << j)){
                        if (bad1 == -1){
                            bad1 = j;
                        }
                        else {
                            bad2 = j;
                        }
                    }
                }

                int are_neighbours = FALSE;
                EDGE *e2 = firstedge[bad1];
                for (int j = 0; j < 4; j++){
                    if (e2->end == bad2){
                        are_neighbours = TRUE;
                    }
                    e2 = e2->next;
                }

                if (!are_neighbours){
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}