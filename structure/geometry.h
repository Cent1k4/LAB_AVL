#pragma once

struct Point
{
	double x;
	double y; 
	Point(double _x = 0, double _y = 0);
};

struct Segment
{
	int id;
	Point p1;
	Point p2;

	Segment();
	Segment(Point a, Point b, int id = -1);

	double getY(double x) const;
};

double crossProduct(const Point& a, const Point& b, const Point& c);

bool doIntersect(const Segment& s1, const Segment& s2);