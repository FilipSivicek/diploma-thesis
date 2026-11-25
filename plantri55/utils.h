#include <vector>

std::vector<int> calc_canon_code(std::vector<int> square, int n, int m, std::vector<std::vector<int>> &neigh){
    int cannon_edge = m + 1;
    std::vector<int> real_cannon_code(2 * m + n + 1, 2 * n + 1);
    for (auto v: square){
        for (int dir = -1; dir < 2; dir += 2){
            for (int e = 0; e < neigh[v].size(); e++){
                // colour of vertex v
                // if some vertex does not have colour, it was discovered by that edge
                std::vector<int> colour(n, -1);
                colour[v] = n + 1;

                // label[i] is which vertex whas discovered i-th
                std::vector<int> label(1);
                label.push_back(v);

                // first edge of i-th vertex
                std::vector<int> first_edge(n);
                first_edge[v] = e;

                // best code for this vertex
                std::vector<int> cannon_code;
                cannon_code.push_back(colour[v]);

                for (int i = 1; i <= n; i++){
                    int curr = label[i];
                    int size = neigh[curr].size();
                    int fe = first_edge[curr];
                    for (int j = 0; j < size; j++){
                        int next = neigh[curr][(size + (fe + j * dir))%size];
                        if (colour[next] == -1){
                            colour[next] = n + label.size();
                            label.push_back(next);
                            cannon_code.push_back(colour[next]);
                            for (int k = 0; k < neigh[next].size(); k++){
                                if (neigh[next][k] == curr){
                                    first_edge[next] = k;
                                    break;
                                }
                            }
                        }
                        else {
                            cannon_code.push_back(colour[next] - n);
                        }
                    }
                    cannon_code.push_back(0);
                }
                for (int i = 0; i < cannon_code.size(); i++){
                    if (real_cannon_code[i] < cannon_code[i]){
                        break;
                    }

                    if (cannon_code[i] < real_cannon_code[i]){
                        real_cannon_code = cannon_code;
                        break;
                    }
                }
            }
        }
    }
    return real_cannon_code;
}

std::vector<int> common_neighbours(int v1, int v2, std::vector<std::vector<int>> &adj_list, std::vector<std::vector<int>> &adj_matrix){
    std::vector<int> ans;
    for (int neigh: adj_list[v1]){
        if(adj_matrix[v2][neigh]){
            ans.push_back(neigh);
        }
    }

    return ans;
}

// v1 and v2 define an edge
// dir - +1 or -1 for clockwise or counter clockwise cycle.
std::vector<std::vector<int>> face(int v1, int v2, int dir, std::vector<std::vector<int>> &adj_list){
    std::vector<vector<int>> ans;
    ans.push_back({v1, v2});
    int prev_v = v1;
    int curr_v = v2;
    while (curr_v != v1){
        int index = 0;
        while (adj_list[curr_v][index] != prev_v){
            index++;
        }
        int sz = adj_list[curr_v].size();
        int new_v = adj_list[curr_v][(sz + index + dir) % sz];
        prev_v = curr_v;
        curr_v = new_v;
        ans.push_back({prev_v, curr_v});
    }
    return ans;
}