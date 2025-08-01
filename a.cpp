#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    vector<pair<int, string>> data = {
        {3, "apple"}, {1, "banana"}, {3, "cherry"}, {2, "date"}
    };

    // Sort by first element (may change relative order of same '3')
    sort(data.begin(), data.end());

    cout << "Using std::sort:\n";
    for (auto& p : data) {
        cout << p.first << " - " << p.second << endl;
    }

    return 0;
}
