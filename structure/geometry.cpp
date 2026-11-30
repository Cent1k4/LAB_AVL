#include"../structure/geometry.h"

Point::Point(double _x, double _y) : x(_x), y(_y) {}

Segment::Segment() : id(-1) {}

Segment::Segment(Point a, Point b, int id) : id(id) {
	if ((a.x < b.x) || ((a.x == b.x) && (a.y < b.y))) {
		p1 = a;
		p2 = b;
	}
	else
	{
		p1 = b;
		p2 = a;
	}
}
	

double Segment::getY(double x) const {
		if (p1.x == p2.x)
			return p1.y;
		return p1.y + (p2.y - p1.y) * (x - p1.x) / (p2.x - p1.x);
}

double crossProduct(const Point& a, const Point& b, const Point& c) {
	return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

bool doIntersect(const Segment& s1, const Segment& s2) {
	double d1 = crossProduct(s1.p1, s1.p2, s2.p1);
	double d2 = crossProduct(s1.p1, s1.p2, s2.p2);
	double d3 = crossProduct(s2.p1, s2.p2, s1.p1);
	double d4 = crossProduct(s2.p1, s2.p2, s1.p2);

	return ((d1 * d2 < 0) && (d3 * d4 < 0));
}