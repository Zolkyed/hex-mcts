#pragma once

#include <vector>


struct UnionFind {
    std::vector<int> parent;
    std::vector<int> groupSize;

    UnionFind(int total) {
        reset(total);
    }

    void reset(int total) {
        parent.resize(total);
        groupSize.assign(total, 1);
        for (int i = 0; i < total; i++) {
            parent[i] = i;
        }
    }

    int findRoot(int element) {
        while (parent[element] != element) {
            parent[element] = parent[parent[element]];
            element = parent[element];
        }
        return element;
    }

    void connect(int first, int second) {
        int firstRoot = findRoot(first);
        int secondRoot = findRoot(second);
        if (firstRoot == secondRoot) {
            return;
        }

        if (groupSize[firstRoot] < groupSize[secondRoot]) {
            int temp = firstRoot;
            firstRoot = secondRoot;
            secondRoot = temp;
        }
        parent[secondRoot] = firstRoot;
        groupSize[firstRoot] += groupSize[secondRoot];
    }

    bool areConnected(int first, int second) {
        return findRoot(first) == findRoot(second);
    }
};
