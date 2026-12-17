#include"../simple_algorithm/simple_algorithm.h"

std::pair<int, int> findIntersectionNaive(const std::vector<Segment>& segs) {
    int n = static_cast<int>(segs.size());
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (doIntersect(segs[i], segs[j])) {
                return { segs[i].id, segs[j].id };
            }
        }
    }
    return { -1, -1 };
}