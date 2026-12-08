#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<algorithm>
#include<utility>
#include<map>

//Debugger functions

void print_arr(std::vector<int> arr){
    for(auto v: arr) std::cout<<v<<" ";
    std::cout<<std::endl;
}

void print_2d(std::vector<std::string> matrix){
    int n = matrix.size();
    for(int i = 0; i<n; i++) std::cout<<matrix[i]<<std::endl;
}

// main

int main(){
    std::ifstream file("foggy_forest.txt");

    if(!file.is_open()){
        std::cerr<<"Error: Couldn't Open file"<<std::endl;
        return 1;
    }

    std::vector<std::string> arr;
    std::string line;
    while(std::getline(file, line)){
        arr.push_back(line);
    }
    file.close();

    int n = arr.size(), m = arr[0].size();
    std::vector<std::pair<int, int>> coords;
    int count_squares = 0;
    for(int i = 0; i<n; i++){
        for(int j = 0; j<m; j++){
            if(arr[i][j] == '#') {coords.push_back({i, j});}
        }
    }

    auto has_hash = [&](int x, int y){
        if(x >= n || x<0 || y>=m || y<0 || arr[x][y]!='#') return false;
        return true;
    };

    for(int i = 0; i<coords.size(); i++){
        for(int j = i+1; j<coords.size(); j++){
            int x1 = coords[i].first, y1 = coords[i].second;
            int x2 = coords[j].first, y2 = coords[j].second;

            int del_x = x2-x1, del_y = y2-y1;

            std::pair<int, int> c1 = {x1 - del_y, y1 + del_x};
            std::pair<int, int> d1 = {x2 - del_y, y2 + del_x};

            if(has_hash(c1.first, c1.second) && has_hash(d1.first, d1.second)) count_squares+=1;

            std::pair<int, int> c2 = {x1 + del_y, y1 - del_x};
            std::pair<int, int> d2 = {x2 + del_y, y2 - del_x};

            if(has_hash(c2.first, c2.second) && has_hash(d2.first, d2.second)) count_squares+=1;

        }
    }
    std::cout<<count_squares/4<<std::endl;
}