#include<iostream>
#include<fstream>
#include<string>
#include<map>
#include<algorithm>
#include<vector>
#include<utility>

int main(){
    std::ifstream file("dusty_shed.txt");

    if(!file.is_open()){
        std::cerr<<"Error: Couldn't Open file"<<std::endl;
        return 1;
    }
    std::map<std::string, int> mp;
    std::string line;
    while(std::getline(file, line)){
        mp[line]+=1;
    }
    file.close();
    
    std::vector<std::pair<std::string, int>> arr(mp.begin(), mp.end());
    std::sort(arr.begin(), arr.end(), [](const auto& a, const auto& b){
        return a.second > b.second;
    });

    int ans1 = 1;
    int count = 0;
    for(auto it = arr.begin(); it<arr.end() && count<3; ++it, ++count){
        ans1*=std::stoi(it->first);
    }

    std::reverse(arr.begin(), arr.end());

    int ans2 = 1;
    count = 0;
    for(auto it = arr.begin(); it<arr.end() && count<3; ++it, ++count){
        ans2*=std::stoi(it->first);
    }
    std::cout<<std::endl;
    std::cout<<"Part 1 answer: "<<ans1<<std::endl;
    std::cout<<"Part 2 answer: "<<ans2<<std::endl;
    return 0;
}