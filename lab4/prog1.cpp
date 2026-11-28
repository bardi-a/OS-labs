#include "contract.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main(){
    cout << "  1 <a> <b> <e>  - Calculate sin_integral(a, b, e)\n";
    cout << "  2 <a> <b>      - Calculate prime_count(a, b)\n";
    string line;
    while (getline(cin, line)){
        if (line.empty()) continue;
        stringstream s(line);
        int cmd;
        if (!(s >> cmd)){
            cout << "Invalid command. Enter 1 or 2\n";
            continue;
        }

        if (cmd == 1){
            float a, b, e;
            if (s >> a >> b >> e){
                if (e <= 0) {
                    cout << "Step e must be greater than 0.\n";
                    continue;
                }
                float integral = sin_integral(a, b, e);
                cout << "sin integral = " << integral << endl;
            }else{
                cout << "Invalid args. Enter 3 float arguments: a, b, e\n";
            }
        }else if (cmd == 2){
            int a, b;
            if (s >> a >> b){
                int count = prime_count(a, b);
                cout << count << " prime numbers\n";
            }else{
                cout << "Invalid args. Enter 2 integer arguments: a, b\n";
            }
        }else{
            cout << "Invalid command. Enter 1 or 2\n";
        }
    }
    return 0;
}
