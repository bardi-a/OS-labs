#include "contract.h"
#include <vector>
#include <cmath>

float sin_integral(float a, float b, float e){
    if (e <= 0) return 0;
    float sum = 0;
    for(float x = a; x <= b; x += e){
        float x_next = (x + e > b) ? b : x + e;
        sum += (std::sin(x) + std::sin(x_next)) / 2 * e;
    }
    return sum;
}

int prime_count(int a, int b){
    if (b < 2) return 0;
    std::vector<bool> nums (b+1, true);
    nums[0] = nums[1] = false;
    for (int p = 2; p*p <= b; p++){
        if (nums[p]){
            for (int i = p*p; i <= b; i += p) nums[i] = false;
        }
    }

    int k = 0;
    for (int i = a; i <= b; i++){
        if (nums[i]) k++;
    }
    return k;
}
