#include <iostream>
#include <functional>
using namespace std;

int main() {
    function<int(int)> nested = [&](int n) -> int {
        if(n<=1) return 1;
        return nested(nested(n-1));  // llamada dentro de llamada
    };

    cout << "Nested recursion (nested(4)) = " << nested(4) << endl;
    return 0;
}
