#include <vector>
#include <unordered_map>
#include <unordered_set>

template <typename T1, typename T2>
std::ostream& operator<<(std::ostream& os, const std::pair<T1, T2>& p){
    os << "{" << p.first<< ", " << p.second << "}";
    return os; 
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v){
    os << "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) os << ", ";
        os << v[i];
    }
    os << "]";
    return os;
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::unordered_set<T>& m)
{
    os << "{";
    bool first = true;
    for (const auto& value : m) {
        if (!first) os << ",";
        first = false;
        os << value;
    }
    os << "}";
    return os;
}

template <typename T>
void dbg(T d){
    #ifdef DEBUG
    cout << d << "\n";
    #endif
}

template <typename T>
void dbg(T d, string name){
    #ifdef DEBUG
    cout << d << " " << name << "\n";
    #endif
}

string to_key(int v1, int v2){
    return to_string(v1) + ":" + to_string(v2);
}

string to_key(std::vector<int> edge){
    return to_string(edge[0]) + ":" + to_string(edge[1]);    
}

/*
@param curr current vertex that is being processed
@param end final vertex. needs to be set appropriatelly for multiple hamiltons paths crossing this gadget
@param n total number of vertices in this gadget (ends of half edges are represented as vertices)
@param need_to_cover edges, which needs to be covered by hamiltonians paths. It is used when this algorithm
is used to check for multiple hamiltonians paths. For 6+ poles you may need to add some edges so that this can work.
Key - v1:v2
@param not_covered number of edges which need to covered by hamiltonian paths but are not yet covered. Hamiltonian path
needs to cover some edges in case of mutliple paths in one gadget
@param forbiden edges which can not be used
@param mask mask of visited vertices. Used to indicate unavailable vertices for paths, which leave some of the
half edges not covered
@param adj_list adjacency list
@param minimum_length lenght of the smallest allowed cycle. Is here to not allow cycles of length 1.

@return true if there exists hamilton path starting at curr, ending at end, not visiting masked vertices, covering all edges from need_to_cover
 and not using any of the forbiden edges.
*/
bool find_hamilton(int curr, int end, int n, unordered_set<string> &need_to_cover, int not_covered_count, unordered_set<string> &forbiden, long long int mask, vector<vector<int>> &adj_list, int minimum_length = 2){
    mask = mask | (1 << curr);
    if (curr == end){
        return mask == ((1 << n) - 1) && (not_covered_count == 0) && (minimum_length <= 0);
    }

    for (auto vert: adj_list[curr]){
        int is_satisfied = 0;
        string key = to_key(curr, vert);
        if (need_to_cover.contains(key)){
            is_satisfied = 1;
        }
        if (!(mask & (1 << vert)) && !forbiden.contains(key)){
            if (find_hamilton(vert, end, n, need_to_cover, not_covered_count - is_satisfied, forbiden, mask, adj_list, minimum_length - 1)){
                return true;
            }
        }
    }

    return false;
}

std::pair<std::vector<int>, string> calc_canon_code(std::vector<int> face, int n, int m, std::vector<std::vector<int>> &neigh){
    unordered_set<int> face_set;
    for (auto vert: face){
        face_set.insert(vert);
    }

    unordered_map<int, int> vert_to_index;
    for (int i = 0; i < face.size(); i++){
        vert_to_index[face[i]] = i;
    }
    std::vector<int> real_cannon_code(2 * m + n + 1, 2 * n + 1);
    int best_v = face[0];
    int best_dir = -1;
    int best_e = face[1];
    for (auto v: face){
        for (int dir = -1; dir < 2; dir += 2){
            for (int e = 0; e < neigh[v].size(); e++){
                if (face_set.contains(neigh[v][e])){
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
                            best_v = v;
                            best_e = neigh[v][e];
                            best_dir = dir;
                            break;
                        }
                    }
                }
            }
        }
    }
    //vert_to_index[best_v] index of vertex 0 of the canon code in the n-gon
    //vert_to_index[best_e] index of vertex 1 if the canon code in the n-gon
    //best_dir direction in which the canon code travels
    return {real_cannon_code, to_key(vert_to_index[best_v], vert_to_index[best_e]) + "|" + to_string(best_dir)};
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

string face_to_key(std::vector<int> face){
    string res = "";
    int min_index = 0;
    for (int i = 1; i < face.size(); i++){
        if (face[i] < face[min_index]){
            min_index = i;
        }
    }
    
    std::vector<int> v = face;
    for (int i = 0; i < face.size(); i++){
        v[i] = face[(i + min_index) % face.size()];
    }

    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) res.append(":");
        res.append(to_string(v[i]));
    }
    
    return res;
}

string face_to_key(std::vector<std::vector<int>> face){
    std::vector<int> v(face.size());
    for (int i = 0; i < face.size(); i++){
        v[i] = face[i][0];
    }

    return face_to_key(v);
}

string vec_to_str(vector<pair<int, int>> v){
    string res = "";
    res.append("[");
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) res.append(",");
        res.append("\"" + to_key(v[i].first, v[i].second) + "\"");
    }
    res.append("]");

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

    std::vector<std::vector<int>> face(int v1, int v2, int dir = 1){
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

    bool contains_b(std::vector<int> forbidden_face){
        #ifdef NOSKIPB
        return false;
        #endif

        std::unordered_set<int> forb;
        for (auto v: forbidden_face){
            forb.insert(v);
        }

        for (int i = 0; i < n; i++){
            if (!forb.contains(i)){
                for (int j = 0; j < list[i].size(); j++){
                    auto f1 = face(i, list[i][j], -1);
                    auto f2 = face(i, list[i][j], 1);
                    int f1_size = f1.size();
                    int f2_size = f2.size();

                    int f1_contains_forbidden = false;
                    for (auto edge: f1){
                        if (forb.contains(edge[0])){
                            f1_contains_forbidden = true;
                        }
                    }
                    int f2_contains_forbidden = false;
                    for (auto edge: f2){
                        if (forb.contains(edge[0])){
                            f2_contains_forbidden = true;
                        }
                    }

                    if (f1_size == 5 && f2_size == 5 && !f1_contains_forbidden && !f2_contains_forbidden){
                        auto f3 = face(i, list[i][(j + 1) % list[i].size()], -1);
                        int f3_contains_forbidden = false;
                        for (auto edge: f3){
                            if (forb.contains(edge[0])){
                                f3_contains_forbidden = true;
                            }
                        }
                        int f3_size = f3.size();
                        if (f3_size == 4 && !f3_contains_forbidden){
                            int inv_ind = inv(i, j);
                            auto f4 = face(list[i][j], list[list[i][j]][(inv_ind + 1) % list[j].size()], -1);
                            int f4_contains_forbidden = false;
                            for (auto edge: f4){
                                if (forb.contains(edge[0])){
                                    f4_contains_forbidden = true;
                                }
                            }
                        
                            int f4_size = f4.size();
                            if (f4_size == 4 && !f4_contains_forbidden){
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