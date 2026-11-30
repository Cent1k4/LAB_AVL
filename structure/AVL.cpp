#include"../structure/AVL.h"

NodeAVL::NodeAVL(const Segment& seg, NodeAVL* left, NodeAVL* right, int height) : _seg(seg), _left(left), _right(right), _height(height) {}

int AVL::getHeight(const NodeAVL* A) const {
	if (A != nullptr)
		return A->_height;
	return 0;
}

int AVL::getBalance(const NodeAVL* A) const {
	if (A != nullptr)
		return getHeight(A->_left) - getHeight(A->_right);
	return 0;
}

void AVL::updateHeight(NodeAVL* A) {
	if (A != nullptr)
		A->_height = 1 + std::max(getHeight(A->_left), getHeight(A->_right));
}

int AVL::compare(const Segment& A, const Segment& B, double x) const {
	if (A.id == B.id) 
		return 0;
	double ya = A.getY(x);
	double yb = B.getY(x);
	const double eps = 1e-9;
	if (std::fabs(ya - yb) > eps)
	{
		if (ya < yb)
			return -1;
		else
			return 1;
	}
	else {
		if (A.id < B.id)
			return -1;
		else
			return 1;
	}
}

NodeAVL* AVL::rotateRight(NodeAVL* A) {
	if (!A || !A->_left) 
		return A;
	NodeAVL* leftChild = A->_left;
	A->_left = leftChild->_right;
	leftChild->_right = A;
	updateHeight(A);
	updateHeight(leftChild);
	return leftChild;
}

NodeAVL* AVL::rotateLeft(NodeAVL* A) {
	if (!A|| !A->_right) return A;
	NodeAVL* rightChild = A->_right;
	A->_right = rightChild->_left;
	rightChild->_left = A;
	updateHeight(A);
	updateHeight(rightChild);
	return rightChild;
}

NodeAVL* AVL::big_right_turn(NodeAVL* A) {
	A->_left = rotateLeft(A->_left);
	return rotateRight(A);
}

NodeAVL* AVL::big_left_turn(NodeAVL* A) {
	A->_right = rotateRight(A->_right);
	return rotateLeft(A);
}

NodeAVL* AVL::balance(NodeAVL* A) {
	if (!A) 
		return nullptr;
	updateHeight(A);
	int raz = getBalance(A);

	if (raz > 1) {
		if (getBalance(A->_left) < 0)
			return big_right_turn(A);
		return rotateRight(A);
	}
	if (raz < -1) {
		if (getBalance(A->_right) > 0)
			return big_left_turn(A);
		return rotateLeft(A);
	}
	return A;
}

NodeAVL* AVL::findMin(NodeAVL* node) const {
	if (!node) 
		return nullptr;
	while (node->_left != nullptr) {
		node = node->_left;
	}
	return node;
}

NodeAVL* AVL::insertRec(NodeAVL* node, const Segment& seg, double x) {
	if (!node) 
		return new NodeAVL(seg);

	int cmp = compare(seg, node->_seg, x);
	if (cmp < 0) {
		node->_left = insertRec(node->_left, seg, x);
	}
	else if (cmp > 0) {
		node->_right = insertRec(node->_right, seg, x);
	}
	else {
		return node;
	}
	return balance(node);
}

NodeAVL* AVL::removeRec(NodeAVL* node, const Segment& seg, double x) {
	if (!node) 
		return nullptr;

	int cmp = compare(seg, node->_seg, x);
	if (cmp < 0) {
		node->_left = removeRec(node->_left, seg, x);
	}
	else if (cmp > 0) {
		node->_right = removeRec(node->_right, seg, x);
	}
	else {
		if (!node->_left) {
			NodeAVL* right = node->_right;
			delete node;
			return right;
		}
		if (!node->_right) {
			NodeAVL* left = node->_left;
			delete node;
			return left;
		}
		NodeAVL* minRight = findMin(node->_right);
		node->_seg = minRight->_seg;
		node->_right = removeRec(node->_right, minRight->_seg, x);
	}
	return balance(node);
}

void AVL::clear(NodeAVL* node) {
	if (node) {
		clear(node->_left);
		clear(node->_right);
		delete node;
	}
}
AVL::AVL() : _head(nullptr) {}

AVL::~AVL() { clear(_head); }

void AVL::insert(const Segment& seg, double x) {
	_head = insertRec(_head, seg, x);
}

void AVL::remove(const Segment& seg, double x) {
	_head = removeRec(_head, seg, x);
}

const Segment* AVL::findAbove(const Segment& seg, double x) const {
	NodeAVL* curr = _head;
	NodeAVL* res = nullptr;
	while (curr) {
		int cmp = compare(seg, curr->_seg, x);
		if (cmp < 0) {
			res = curr;
			curr = curr->_left;
		}
		else {
			curr = curr->_right;
		}
	}
	if (res != nullptr) 
		return &(res->_seg);
	else
		return nullptr;
}

const Segment* AVL::findBelow(const Segment& seg, double x) const {
	NodeAVL* curr = _head;
	NodeAVL* res = nullptr;
	while (curr) {
		int cmp = compare(seg, curr->_seg, x);
		if (cmp > 0) {
			res = curr;
			curr = curr->_right;
		}
		else {
			curr = curr->_left;
		}
	}
	if (res != nullptr) 
		return &(res->_seg);
	else 
		return nullptr;
}