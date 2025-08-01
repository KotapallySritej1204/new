#include <iostream>
#include <list>
using namespace std;
int main() {
    list<int> lst;
    lst.push_back(10);
    lst.push_back(20);
    lst.push_front(5);
    for (int val : lst) {
        cout << val << " ";
    }
    cout << endl;
    return 0;
}
