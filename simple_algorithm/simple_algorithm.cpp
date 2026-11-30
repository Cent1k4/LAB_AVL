#include"../simple_algorithm/simple_algorithm.h"

std::pair<int, int> findIntersectionNaive(const std::vector<Segment>& segments) {
	for (int i = 0; i < segments.size(); i++) {
		for (int j = i + 1; j < segments.size(); j++) {
			if (doIntersect(segments[i], segments[j])) {
				return { segments[i].id, segments[j].id };
			}
		}
	}
	return { -1, -1 };
}