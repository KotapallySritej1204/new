#include<iostream>
#include<queue>
using namespace std;
class ABC{
    int V;
    vector<vector<int>> adj;
    public:
        ABC(int v){
            V=v;
            adj.resize(v);
        }
        void AddE(int u, int v){
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        void DFS(int start){
            queue<int> q;
            vector<bool> visited(V,false);
            visited[start]=true;
            q.push(start);
            while(!q.empty()){
                int vertex = q.front();
                q.pop();
                cout<<vertex<<" ";
                for(int n : adj[vertex]){
                if(!visited[n]){
                    visited[n]=true;
                    q.push(n);
                }
            }
            }
        }
};
int main(){
    ABC a(1);
    a.AddE(1,4);
    a.AddE(1,5);
    a.AddE(2,6);
    a.AddE(5,7);
    a.DFS(1);
    return 0;
}
