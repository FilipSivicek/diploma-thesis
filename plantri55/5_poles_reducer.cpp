#include <fstream>
#include <iostream>
#include <string>
#include <bits/stdc++.h>

using namespace std;

#include "utils.h"

string vec_to_str(vector<int> v){
    string res = "";
    res.append("(");
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) res.append(",");
        res.append(to_string(v[i]));
    }
    res.append(")");

    return res;
}

template <typename K, typename V>
std::ostream& operator<<(std::ostream& os, const std::map<K, V>& m)
{
    os << "{\n";
    bool first = true;
    for (const auto& [key, value] : m) {
        if (!first) os << ",\n";
        first = false;
        os << "\"" << key << "\": " << value;
    }
    os << "\n}";
    return os;
}

vector<vector<vector<pair<int, int>>>> five_poles_pairs;

// start - inclusive, end - exclusive
vector<vector<vector<pair<int, int>>>> generate_pairs(int start, int end){
    if (end - start < 2){
        return {{{}}};
    }
    vector<vector<vector<pair<int, int>>>> ans((end - start) / 2 + 1);
    ans[0] = {{}};
    for (int i = start; i < end - 1; i++){
        for (int j = i + 1; j < end; j++){
            auto higher = generate_pairs(j + 1, end);
            auto lower = generate_pairs(i + 1, j);
            for (int size_lower = 0; size_lower < lower.size(); size_lower++){
                for (int size_higher = 0; size_higher < higher.size(); size_higher++){
                    for (auto set_lower: lower[size_lower]){
                        for (auto set_higher: higher[size_higher]){
                            vector<pair<int, int>> app = {{i, j}};
                            app.insert(app.end(), set_lower.begin(), set_lower.end());
                            app.insert(app.end(), set_higher.begin(), set_higher.end());
                            ans[size_lower + size_higher + 1].push_back(app);
                        }
                    }
                }
            }
        }
    }

    return ans;
}

vector<string> solve_pentagon(vector<int> pentagon, vector<vector<int>> &adj_list){
    int n = adj_list.size();
    vector<string> ans;
    int total_crosings = five_poles_pairs.size();
    unordered_set<int> fc;
    long long int mask = 0;
    for (auto vert: pentagon){
        mask |= (1 << vert);
        fc.insert(vert);
    }

    int start, end;
    for (auto vert: adj_list[pentagon[0]]){
        if (!fc.contains(vert)){
            start = vert;
            break;
        }
    }

    for (auto vert: adj_list[start]){
        if (!fc.contains(vert)){
            end = vert;
            break;
        }
    }

    unordered_set<string> dummy_set;
    if (find_hamilton(start, end, n, dummy_set, 0, dummy_set, mask, adj_list)){
        ans.push_back("[\":\"]");
    }


    for (int i = 1; i < total_crosings; i++){
        for (auto pairs: five_poles_pairs[i]){
            int total_pairs = pairs.size();
            unordered_set<string> need_to_cover;
            unordered_set<string> forbiden;
            unordered_set<int> present_vertices;

            for (auto pair: pairs){
                present_vertices.insert(pentagon[pair.first]);
                present_vertices.insert(pentagon[pair.second]);
                forbiden.insert(to_key(pentagon[pair.first], pentagon[pair.second]));
                forbiden.insert(to_key(pentagon[pair.second], pentagon[pair.first]));
            }
            
            long long mask = 0;
            for (auto vert: pentagon){
                if (!present_vertices.contains(vert)){
                    mask |= (1 << vert);
                }
            }
            
            for (int i = 0; i < total_pairs - 1; i++){
                need_to_cover.insert(to_key(pentagon[pairs[i].second], pentagon[pairs[i + 1].first]));
                adj_list[pentagon[pairs[i].second]].push_back(pentagon[pairs[i + 1].first]);
            }
            

            if (find_hamilton(pentagon[pairs[0].first], 
                pentagon[pairs[total_pairs - 1].second], n, need_to_cover, total_pairs - 1,
                forbiden, mask, adj_list)){
                dbg(pairs, "sucessfull pairs");
                ans.push_back(vec_to_str(pairs));
            }

            for (int i = 0; i < total_pairs - 1; i++){
                adj_list[pentagon[pairs[i].second]].pop_back();
            }

            #ifdef DEBUG
            cout << pentagon[pairs[0].first] << " pentagon[pairs[0].first]\n";
            cout << pentagon[pairs[total_pairs - 1].second] << " pentagon[pairs[total_pairs - 1].second]\n";
            cout << need_to_cover << " need_to_cover\n";
            cout << total_pairs - 1 << " total_pairs - 1\n";
            cout << forbiden << " forbiden\n";
            cout << mask << " mask\n";
            cout << pentagon << " pentagon\n";
            cout << "\n";
            #endif
        }
    }

    return ans;
}

int main(int argc, char *argv[]){
    five_poles_pairs = generate_pairs(0, 5);
    dbg(five_poles_pairs);
    ifstream f(argv[1]);

    map<string, vector<string>> sols;
    unordered_set<string> canon_codes;

    vector<vector<int>> pentagons;
    vector<int> neigh_8;
    string line;
    vector<int> cn;
    string canon_code;
    while(getline(f, line)){
        int num;
        string str;
        stringstream ss(line);
        ss >> num;
        ss >> str;
        vector<vector<int>> matrix(num, vector<int>(num, 0));
        vector<vector<int>> adj_list(num);

        int vert = 0;
        for (char c: str){
            if (c == ','){
                vert++;
            }
            else {
                matrix[vert][c - 'a'] = 1;
                adj_list[vert].push_back(c - 'a');
            }
        }
        AdjList list = AdjList(adj_list);
        unordered_set<string> bad_places;
        int total_bad_places = 0;

        pentagons.clear();
        for (int i = 0; i < num; i++){
            for (auto neigh: list.list[i]){
                auto face = list.face(i, neigh);
                if (face.size() == 5){
                    vector<int> verts(5);
                    for (int j = 0; j < 5; j++){
                        verts[j] = face[j][0];
                    }
                    pentagons.push_back(verts);
                }
                if (face.size() == 4){
                    auto face2 = list.face(neigh, i);
                    if (face2.size() == 4){
                        if (!bad_places.contains(face_to_key(face2))){
                            bad_places.insert(face_to_key(face2));
                            reverse(face2.begin(), face2.end());
                            bad_places.insert(face_to_key(face2));
                            total_bad_places++;
                        }
                    }
                }
            }
        }
        dbg(total_bad_places, " total_bad_places\n");
        
        for (auto pent: pentagons){
            int not_covered_bad_places_count = total_bad_places;
            unordered_set<string> not_covered_bad_places = bad_places;
            for (int k = 0; k < pent.size(); k++){
                int v1 = pent[k];
                int v2 = pent[(k + 1) % pent.size()];
                auto other_face = list.face(v2, v1);

                #ifdef DEBUG
                cout << other_face << " other_face\n";
                #endif
                string key = face_to_key(other_face);
                if (not_covered_bad_places.contains(key)){
                    not_covered_bad_places_count--;
                    not_covered_bad_places.erase(key);
                    reverse(other_face.begin(), other_face.end());
                    key = face_to_key(other_face);
                    not_covered_bad_places.erase(key);
                }
            }

            #ifdef DEBUG
            cout << not_covered_bad_places_count << " not_covered_bad_places_count\n";
            #endif

            if (not_covered_bad_places_count <= 1){
                #ifdef DEBUG
                cout << list.contains_b(pent) << " list.contains_b(pent)\n";
                #endif
                if (!list.contains_b(pent)){
                    // not solving the same problem twice -> canonical codes
                    auto calc_cc  = calc_canon_code(pent, num, 3 * num, adj_list);
                    canon_code = vec_to_str(calc_cc.first);
                    if (!canon_codes.contains(canon_code)){
                        canon_codes.insert(canon_code);
                        sols[canon_code + "|" + calc_cc.second] = solve_pentagon(pent, adj_list);
                    }
                }
            }
            if (not_covered_bad_places_count == 2){
                string not_covered_face = *not_covered_bad_places.begin();
                stringstream ss(not_covered_face);
                string token;

                getline(ss, token, ':');
                int v1 = stoi(token);
                getline(ss, token, ':');
                int v2 = stoi(token);

                // direction to get the new face
                int dir = 1;
                string key2 = face_to_key(list.face(v1, v2));
                if (key2 == not_covered_face){
                    dir = -1;
                }

                bool are_connected = false;
                auto nc_face = list.face(v1, v2, -1 * dir);
                for (auto edge: nc_face){
                    if (not_covered_bad_places.contains(face_to_key(list.face(edge[0], edge[1], dir)))){
                        are_connected = true;
                    }
                }

                if (!are_connected && !list.contains_b(pent)){
                    auto calc_cc  = calc_canon_code(pent, num, 3 * num, adj_list);
                    canon_code = vec_to_str(calc_cc.first);
                    if (!canon_codes.contains(canon_code)){
                        canon_codes.insert(canon_code);
                        sols[canon_code + "|" + calc_cc.second] = solve_pentagon(pent, adj_list);
                    }
                }
            }
        }
    }
    cout << sols << "\n"; //*/
}