#include <iostream>
#include <functional>
using namespace std;

int main() {
    function<int(int*)> factorial = [&](int* n) -> int {
        if (*n <= 1) return 1;
        int m = *n - 1;
        return *n * factorial(&m);
    };

    int num = 5;
    cout << "Factorial de 5 = " << factorial(&num) << endl;
    return 0;
}
