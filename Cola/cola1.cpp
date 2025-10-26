#include <iostream>
#include <functional>
using namespace std;

int main() {
    int arr[] = {1,2,3,4,5};
    int n = sizeof(arr)/sizeof(arr[0]);

    function<int(int*, int)> suma = [&](int* ptr, int len) -> int {
        if(len==0) return 0;
        return *ptr + suma(ptr+1, len-1);  // llamada de cola
    };

    cout << "Suma usando punteros = " << suma(arr,n) << endl;

    // Con for-each
    int total = 0;
    for(int x: arr) total += x;
    cout << "Suma usando for-each = " << total << endl;

    return 0;
}

