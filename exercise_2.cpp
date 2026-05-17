#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <vector>

class DSU {
    std::vector<int> parent, rank;
    int groups;
public:
    DSU(int N) : parent(N+1), rank(N+1, 0), groups(N) {
        for (size_t i = 1; i <= N; i++)
        {
            parent[i] = i;
        }
    }

    int find(int x) {
        if (parent[x] != x) { parent[x] = find(parent[x]); }
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x), ry = find(y);
        if (rx == ry) return;
        if (rank[rx] > rank[ry])
            parent[ry] = rx;
        else {
            parent[rx] = ry;
            if (rank[rx] == rank[ry]) {
                rank[ry] = rank[ry] + 1;
            }
        }
        groups--;
    }

    void print() {
        std::cout<< groups << std::endl;
    }
};

int main(int argc, char** argv)
{
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <filename>" << std::endl;
        return 1;
    }

    std::ifstream ifs(argv[1]);

    if (!ifs.is_open()) {
        std::cerr << "Failed to open file: " << argv[1] << std::endl;
        return 1;
    }

    int N, M;
    while (ifs >> N >> M) {
        if (N == 0 && M == 0) break;
        DSU dsu(N);
        //dsu.print();
        for (size_t k = 0; k < M; k++)
        {
            int i, j;
            ifs >> i >> j;
            dsu.unite(i, j);
        }
        dsu.print();
    }
    return 0;
}