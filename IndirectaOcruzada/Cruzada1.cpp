#include <iostream>
#include <functional>
using namespace std;

int main() {
    function<void(int)> A;
    function<void(int)> B;

    A = [&](int n){
        if(n<=0) return;
        cout << "A: " << n << endl;
        B(n-1);
    };
    
    B = [&](int n){
        if(n<=0) return;
        cout << "B: " << n << endl;
        A(n-1);
    };

    A(3);
    return 0;
}
