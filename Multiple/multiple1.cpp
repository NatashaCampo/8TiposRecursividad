 #include <iostream>
#include <functional>
using namespace std;

int main() {
    function<int(int)> fib = [&](int n) -> int {
        if(n<=1) return n;
        return fib(n-1) + fib(n-2);  // dos llamadas recursivas
    };

    cout << "Fibonacci(6) = " << fib(6) << endl;

    // Con for-each: generar primeros 6 números
    int nums[6];
    for(int i=0;i<6;i++) nums[i] = fib(i);
    cout << "Fibonacci array: ";
    for(int x: nums) cout << x << " ";
    cout << endl;

    return 0;
}
