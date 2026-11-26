#include <iostream>
#include <locale>
#include <fstream>
#include <vector>
#include <map>
#include <string>

using namespace std;

#include "utils.h"

template <typename T>
std::ostream& operator<<(std::ostream& os, const std::vector<T>& v){
    os << "";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) os << " ";
        os << v[i];
    }
    os << "";
    return os;
}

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

int main(int argc, char *argv[]){
    std::vector<unsigned char> data((std::istreambuf_iterator<char>(std::cin)),
                                 std::istreambuf_iterator<char>());
    
    int index = 15;
    while (index < data.size()){
        int v = (int)data[index]; // number of vertices
        index++;
        vector<vector<int>> adj_matrix(v, vector<int>(v, 0));
        vector<vector<int>> adj_list(v);
        for (int i = 0; i < v; i++){
            int curr = (int)data[index];
            index++;
            while (curr != 0){
                adj_list[i].push_back(curr - 1);
                adj_matrix[i][curr - 1] = 1;
                adj_matrix[curr - 1][i] = 1;

                curr = (int)data[index];
                index++;
            }
        }

        AdjList list = AdjList(adj_list);
        bool has_four = list.contains_4();
        bool has_four_neigh = list.contains_ladder();
        bool has_b = list.contains_b();
        #ifndef DEBUG
        if (has_four && !has_four_neigh && !has_b){
        #endif
            //for (auto row: adj_matrix){
            //    cout << row << "\n";
            //}
            cout << list.to_plantri_code() << "\n";
            //cout << "\n\n";
        #ifndef DEBUG
        }
        #endif
    }
}