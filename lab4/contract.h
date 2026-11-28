#ifndef CONTRACT_H
#define CONTRACT_H

extern "C" {
float sin_integral(float a, float b, float e);
int prime_count(int a, int b);
}

using sin_integral_t = float(*)(float, float, float);
using prime_count_t = int(*)(int, int);
#endif
