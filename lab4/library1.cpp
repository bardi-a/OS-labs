#include "contract.h"
#include <cmath>

float sin_integral(float a, float b, float e){
    if (e <= 0) return 0;
    float sum = 0;
    for (float x = a; x < b; x += e){
        sum += std::sin(x + e / 2) * e;
    }
    return sum;
}

int prime_count(int a, int b){
    int k = 0;
    for (int x = a; x <= b; x++){
        bool prime = true;
        if (x < 2) continue;
        for (int i = 2; i * i <= x; i++){
            if (x % i == 0){
                prime = false;
                break;
            }
        }
        if (prime) k++;
    }
    return k;
}
