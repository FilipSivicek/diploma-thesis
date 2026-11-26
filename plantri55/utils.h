#include <vector>
#include <unordered_map>
#include <unordered_set>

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
std::vector<std::vector<int>> FACE(int v1, int v2, int dir, std::vector<std::vector<int>> &adj_list){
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

string to_key(int v1, int v2){
    return to_string(v1) + ":" + to_string(v2);
}

string to_key(std::vector<int> edge){
    return to_string(edge[0]) + ":" + to_string(edge[1]);    
}

std::vector<std::vector<int>> DUAL(std::vector<std::vector<int>> &adj_list){
    std::unordered_set<string> solved;
    std::unordered_map<string, int> edge_to_vert;
    std::vector<vector<vector<int>>> dual_edges;
    int n = adj_list.size();
    int curr_v = 0;
    for (int i = 0; i < n; i++){
        for (auto v2: adj_list[i]){
            string key = to_key(i, v2);
            if (!solved.contains(key)){
                auto fc = FACE(i, v2, 1, adj_list);
                dual_edges.push_back(fc);
                for (auto edge: fc){
                    string key = to_key(edge);
                    edge_to_vert[key] = curr_v;
                    solved.insert(key);
                }
                curr_v++;
            }
        }
    }

    std::vector<vector<int>> res(curr_v);
    for (int i = 0; i < curr_v; i++){
        for (auto edge: dual_edges[i]){
            string key = to_key(edge[1], edge[0]);
            res[i].push_back(edge_to_vert[key]);
        }
    }
    return res;
}

int DEG(int v, std::vector<vector<int>> &adj_list){
    return adj_list[v].size();
}

int NEXT(int v, int neigh, std::vector<vector<int>> &adj_list){
    return adj_list[v][(neigh + 1) % DEG(v, adj_list)];
}

int PREV(int v, int neigh, std::vector<vector<int>> &adj_list){
    return adj_list[v][(neigh - 1 + DEG(v, adj_list)) % DEG(v, adj_list)];
}

int INV(int v, int neigh, std::vector<vector<int>> &adj_list){
    int v2 = adj_list[v][neigh];
    for (int i = 0; i < DEG(v2, adj_list); i++){
        if (adj_list[v2][i] == v){
            return i;
        }
    }
    return -1;
}

string to_plantri_code(std::vector<vector<int>> &adj_list){
    string res = to_string(adj_list.size()) + " ";
    for (int i = 0; i < adj_list.size(); i++){
        for (auto vert: adj_list[i]){
            res += 'a' + vert;
        }
        if (i != adj_list.size() - 1){
            res += ',';
        }
    }
    return res;
}

class AdjList{
  public:
    int n = 0;
    std::vector<vector<int>> list;
    AdjList(int n): n(n){}

    AdjList(std::vector<vector<int>> list):list(list){
        n = list.size();
    }

    int deg(int v){
        return list[v].size();
    }

    int next(int v, int neigh){
        return list[v][(neigh + 1) % deg(v)];
    }

    int prev(int v, int neigh){
        return list[v][(neigh - 1 + deg(v)) % deg(v)];
    }

    int inv(int v, int neigh){
        int v2 = list[v][neigh];
        for (int i = 0; i < deg(v2); i++){
            if (list[v2][i] == v){
                return i;
            }
        }
        return -1;
    }

    string to_plantri_code(){
        string res = to_string(n) + " ";
        for (int i = 0; i < n; i++){
            for (auto vert: list[i]){
                res += 'a' + vert;
            }
            if (i != n - 1){
                res += ',';
            }
        }
        return res;
    }

    std::vector<std::vector<int>> face(int v1, int v2, int dir){
        std::vector<vector<int>> ans;
        ans.push_back({v1, v2});
        int prev_v = v1;
        int curr_v = v2;
        while (curr_v != v1){
            int index = 0;
            while (list[curr_v][index] != prev_v){
                index++;
            }
            int sz = list[curr_v].size();
            int new_v = list[curr_v][(sz + index + dir) % sz];
            prev_v = curr_v;
            curr_v = new_v;
            ans.push_back({prev_v, curr_v});
        }
        return ans;
    }

    std::vector<std::vector<int>> dual(){
        std::unordered_set<string> solved;
        std::unordered_map<string, int> edge_to_vert;
        std::vector<vector<vector<int>>> dual_edges;
        int curr_v = 0;
        for (int i = 0; i < n; i++){
            for (auto v2: list[i]){
                string key = to_key(i, v2);
                if (!solved.contains(key)){
                    auto fc = face(i, v2, 1);
                    dual_edges.push_back(fc);
                    for (auto edge: fc){
                        string key = to_key(edge);
                        edge_to_vert[key] = curr_v;
                        solved.insert(key);
                    }
                    curr_v++;
                }
            }
        }

        std::vector<vector<int>> res(curr_v);
        for (int i = 0; i < curr_v; i++){
            for (auto edge: dual_edges[i]){
                string key = to_key(edge[1], edge[0]);
                res[i].push_back(edge_to_vert[key]);
            }
        }
        return res;
    }

    bool contains_b(){
        for (int i = 0; i < n; i++){
            for (int j = 0; j < list[i].size(); j++){
                int f1_size = face(i, list[i][j], -1).size();
                int f2_size = face(i, list[i][j], 1).size();
                if (f1_size == 5 && f2_size == 5){
                    int f3_size = face(i, list[i][(j + 1) % list[i].size()], -1).size();
                    if (f3_size == 4){
                        int inv_ind = inv(i, j);
                        int f4_size = face(list[i][j], list[list[i][j]][(inv_ind + 1) % list[j].size()], -1).size();
                        if (f4_size == 4){
                            return true;
                        }
                    }
                }
            }
        }

        return false;
    }

    bool contains_b(std::vector<vector<int>> forbidden_face){
        std::unordered_set<int> forb;
        for (auto edge: forbidden_face){
            forb.insert(edge[0]);
            forb.insert(edge[1]);
        }

        for (int i = 0; i < n; i++){
            if (!forb.contains(i)){
                for (int j = 0; j < list[i].size(); j++){
                    int f1_size = face(i, list[i][j], -1).size();
                    int f2_size = face(i, list[i][j], 1).size();
                    if (f1_size == 5 && f2_size == 5){
                        int f3_size = face(i, list[i][(j + 1) % list[i].size()], -1).size();
                        if (f3_size == 4){
                            int inv_ind = inv(i, j);
                            int f4_size = face(list[i][j], list[list[i][j]][(inv_ind + 1) % list[j].size()], -1).size();
                            if (f4_size == 4){
                                return true;
                            }
                        }
                    }
                }
            }
        }

        return false;
    }

    bool contains_4(){
        for (int i = 0; i < n; i++){
            for (int j = 0; j < list[i].size(); j++){
                int f1_size = face(i, list[i][j], -1).size();
                if (f1_size == 4){
                    return true;
                }
            }
        }

        return false;
    }

    bool contains_ladder(){
        for (int i = 0; i < n; i++){
            for (int j = 0; j < list[i].size(); j++){
                int f1_size = face(i, list[i][j], -1).size();
                int f2_size = face(i, list[i][j], 1).size();
                if (f1_size == 4 && f2_size == 4){
                    return true;
                }
            }
        }

        return false;
    }
};