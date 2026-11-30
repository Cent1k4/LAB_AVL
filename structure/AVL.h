#pragma once
#include<algorithm>
#include<cmath>
#include"../structure/geometry.h"

struct NodeAVL
{
	Segment _seg;
	NodeAVL* _left;
	NodeAVL* _right;
	int _height;

	NodeAVL(const Segment& seg = Segment(), NodeAVL* left = nullptr, NodeAVL* right = nullptr, int height = 1);
};

class AVL
{
	NodeAVL* _head;

	int getHeight(const NodeAVL* A) const;
	int getBalance(const NodeAVL* A) const;
	void updateHeight(NodeAVL* A);
	int compare(const Segment& a, const Segment& b, double x) const;

	NodeAVL* rotateLeft(NodeAVL* A);
	NodeAVL* rotateRight(NodeAVL* A);
	NodeAVL* big_right_turn(NodeAVL* A);
	NodeAVL* big_left_turn(NodeAVL* A);
	NodeAVL* balance(NodeAVL* A);
	NodeAVL* findMin(NodeAVL* A) const;
	NodeAVL* insertRec(NodeAVL* A, const Segment& seg, double x);
	NodeAVL* removeRec(NodeAVL* A, const Segment& seg, double x);
	void clear(NodeAVL* A);

public:
	AVL();
	~AVL();
	AVL(const AVL&) = delete;
	AVL& operator=(const AVL&) = delete;
	void insert(const Segment& seg, double x);
	void remove(const Segment& seg, double x);
	const Segment* findAbove(const Segment& seg, double x) const;
	const Segment* findBelow(const Segment& seg, double x) const;
};