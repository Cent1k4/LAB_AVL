#include "algorithm_AVL.h"
#include "../structure/AVL.h"
#include <algorithm>

struct Event {
    double x;
    bool isLeft;
    int index;
};

bool compareEvents(const Event& a, const Event& b) {
    if (a.x < b.x)
        return true;
    if (a.x > b.x)
        return false;
    return a.isLeft > b.isLeft;
}

std::pair<int, int> findIntersectionAVL(const std::vector<Segment>& segments) {
    std::vector<Event> events;
    events.reserve(segments.size() * 2);

    for (int i = 0; i < static_cast<int>(segments.size()); i++) {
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
    for (const auto& ev : events) {
        const Segment& s = segments[ev.index];

        if (ev.isLeft) {
            tree.insert(s, ev.x);
            const Segment* above = tree.findAbove(s, ev.x);
            const Segment* below = tree.findBelow(s, ev.x);
            if (above && doIntersect(*above, s)) return { above->id, s.id };
            if (below && doIntersect(*below, s)) return { below->id, s.id };
        }
        else {
            const Segment* above = tree.findAbove(s, ev.x);
            const Segment* below = tree.findBelow(s, ev.x);
            if (above && below && doIntersect(*above, *below)) return { above->id, below->id };
            tree.remove(s, ev.x);
        }
    }
    return { -1, -1 };
}