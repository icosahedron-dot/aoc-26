#include<iostream>
#include<string>
#include<vector>
#include<fstream>
#include<algorithm>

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
    int count_squares = 0;
    for(int i = 0; i<n; i++){
        for(int j = 0; j<m; j++){
            if(arr[i][j] == '#'){
                for(int k = 1; k<std::min(n-i, m-j); k++){
                    if(arr[i][j+k] == '#' && arr[i+k][j] == '#' && arr[i+k][j+k] == '#') count_squares+=1;
                }
            }
        }
    }
    std::cout<<count_squares<<std::endl;
}