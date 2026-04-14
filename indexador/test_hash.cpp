#include <iostream>
#include <unordered_map>
using namespace std;
int main() {
    unordered_map<int, int> m;
    m[1] = 10;
    int* p = &m[1];
    for (int i=2; i<10000; i++) m[i] = i;
    cout << (*p == 10 ? "VALID" : "INVALID") << endl;
    return 0;
}
