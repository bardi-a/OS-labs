#include "contract.h"
#include <iostream>
#include <string>
#include <vector>
#include <dlfcn.h>
#include <sstream>

using namespace std;

static sin_integral_t sinf;
static prime_count_t primef;

int main(){
    const char* lib_paths[2] = {"./library1.so", "./library2.so"};
    int current_lib = 0;
    void* library = dlopen(lib_paths[current_lib], RTLD_LOCAL | RTLD_NOW);
    if (!library){
        cerr << "Failed to load library\n";
        exit(1);
    }

    sinf = (sin_integral_t)dlsym(library, "sin_integral");
    if (!sinf){
        cerr << "Failed to find sin function implementation\n";
        exit(1);
    }

    primef = (prime_count_t)dlsym(library, "prime_count");
    if (!primef){
        cerr << "Failed to find prime counter function implementation\n";
        exit(1);
    }

    cout << "Commands:\n0 - Switch library\n1 a b e - sin_integral\n2 a b - prime_count\n";
    string line;

    while(getline(cin, line)){
        if (line.empty()) continue;
        stringstream s(line);
        int cmd;
        if (!(s >> cmd)){
            cout << "Invalid command. Enter 1 or 2\n";
            continue;
        }
        
        if (cmd == 0){
            dlclose(library);
            current_lib = 1 - current_lib;
            library = dlopen(lib_paths[current_lib], RTLD_LOCAL | RTLD_NOW);
            if (!library){
                cerr << "Failed to load library\n";
                exit(1);
            }

            sinf = (sin_integral_t)dlsym(library, "sin_integral");
            if (!sinf){
                cerr << "Failed to find sin function implementation\n";
                exit(1);
            }

            primef =  (prime_count_t)dlsym(library, "prime_count");
            if (!primef){
                cerr << "Failed to find prime counter function implementation\n";
                exit(1);
            }
        }else if (cmd == 1){
            float a, b, e;
            if (s >> a >> b >> e){
                if (e <= 0) {
                    cout << "Step e must be greater than 0.\n";
                    continue;
                }
                float integral = sinf(a, b, e);
                cout << "sin integral = " << integral << endl;
            }else{
                cout << "Invalid args. Enter 3 float arguments: a, b, e\n";
            }
        }else if (cmd == 2){
            int a, b;
            if (s >> a >> b){
                int count = primef(a, b);
                cout << count << " prime numbers\n";
            }else{
                cout << "Invalid args. Enter 2 integer arguments: a, b\n";
            }
        }else{
            cout << "Invalid command. Enter 1 or 2\n";
        }
    }
    dlclose(library);
    return 0;
}
