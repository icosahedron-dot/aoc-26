#include<iostream>
#include<fstream>
#include<string>
#include<vector>

int find_map(char c){
    if(c == 'r') return 1;
    else if(c == 'o') return 2;
    else if(c == 'y') return 3;
    else if(c == 'g') return 4;
    else if(c == 'b') return 5;
    else return 6;
}

char reverse_map(int code){
    if(code == 1) return 'r';
    else if(code == 2) return 'o';
    else if(code == 3) return 'y';
    else if(code == 4) return 'g';
    else if(code == 5) return 'b';
    else if(code == 6) return 'v';
}

int find_cost(std::string line){
    std::vector<int> inp;
    for(auto& c: line){
        inp.push_back(find_map(c));
    }

    int cost = 0;
    int curr = 1;
    for(size_t i = 0; i<inp.size(); i++){
        if(inp[i]==curr) cost+=6;
        else if (inp[i] > curr) cost += (inp[i]-curr);
        else cost+=(6 - curr + inp[i]);
        curr = inp[i];
    }

    return cost;
}

int main(){
    std::ifstream file("fulminating_farmland.txt");

    if(!file.is_open()){
        std::cerr<<"Error: Couldn't Open file"<<std::endl;
        return 1;
    }
    std::string line;
    std::getline(file, line);
    file.close();

    int cost = find_cost(line);
    std::cout<<cost<<std::endl;

    int arr[6] = {0, 0, 0, 0, 0, 0};
    for(auto c: line)   arr[find_map(c)-1]+=1;

    std::string longest (arr[0], 'r');
    for(int i = 5; i>0; i--){
        std::string str(arr[i], reverse_map(i+1));
        longest+=str;
    }

    std::cout<<longest<<std::endl;
    std::cout<<find_cost(longest)<<std::endl;

    return 0;
}