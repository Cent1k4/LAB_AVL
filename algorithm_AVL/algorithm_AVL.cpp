#include "algorithm_AVL.h"
#include "../structure/AVL.h"
#include <algorithm>

struct Event {
    double x;
    bool isLeft;
    int index;
};

bool compareEvents(Event a, Event b) {
    if (a.x < b.x) 
        return true;
    if (a.x > b.x) 
        return false;
    return a.isLeft > b.isLeft;
}

std::pair<int, int> findIntersectionAVL(const std::vector<Segment>& segments) {
    std::vector<Event> events;

    for (int i = 0; i < segments.size(); i++) {
        double x1 = segments[i].p1.x;
        double x2 = segments[i].p2.x;

        if (x1 < x2) {
            events.push_back({ x1, true, i });
            events.push_back({ x2, false, i });
        }
        else {
            events.push_back({ x2, true, i });
            events.push_back({ x1, false, i });
        }
    }

    std::sort(events.begin(), events.end(), compareEvents);

    AVL tree;
    for (int i = 0; i < events.size(); i++) {
        Event e = events[i];
        Segment s = segments[e.index];

        if (e.isLeft) {
            tree.insert(s, e.x);

            const Segment* above = tree.findAbove(s, e.x);
            const Segment* below = tree.findBelow(s, e.x);

            if (above != nullptr && doIntersect(s, *above)) {
                return { s.id, above->id };
            }
            if (below != nullptr && doIntersect(s, *below)) {
                return { s.id, below->id };
            }
        }
        else {
            const Segment* above = tree.findAbove(s, e.x);
            const Segment* below = tree.findBelow(s, e.x);

            if (above != nullptr && below != nullptr && doIntersect(*above, *below)) {
                return { above->id, below->id };
            }
            tree.remove(s, e.x);
        }
    }

    return { -1, -1 };
}