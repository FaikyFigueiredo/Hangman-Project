/*#include <iostream>
#include <cstring>*/
#include <chrono>
#include <random>

int randomNumber(int linesMax){
    unsigned int seed = std::chrono::steady_clock::now().time_since_epoch().count();
    std::default_random_engine generator(seed);
    std::uniform_int_distribution<int> distribution(1,linesMax);
    return distribution(generator);
}
int compareStrs(std::string array1,std::string array2){
    int len = array1.size();
    int equal = 1;
    int i = 0;
    for(i = 0; i<len ; i++){
        if (array1[i] != array2[i]){
            equal = 0;
        }
    }
    return equal;
}