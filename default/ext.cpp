#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
#include <iostream>
using namespace std;
using namespace __gnu_pbds;
template <class T> using Ordered_set = tree<T, null_type, 
less<T>, rb_tree_tag,tree_order_statistics_node_update>;
int main() {
    Ordered_set <pair<int,int> > a;
    a.insert({1,0});
    cout << (a.find_by_order(2))->first<<" "<<(a.find_by_order(2))->second << endl;
    cout << (a.order_of_key({10,12})) << endl; //output is 3
    Ordered_set<int> s, left, right;
    s.insert(1); s.insert(2); s.insert(4);
    // 我想插入 3
    s.split(2, right);   // s = {1,2}, right = {4}
    s.insert(3);         // 插入到 s , s = {1,2,3}
    s.join(right);       // 合併回來
    // s = {1,2,3,4}
}
