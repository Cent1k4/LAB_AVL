#pragma once
#include <vector>
#include <string>
#include "../structure/geometry.h"

double randNum(double a, double b);

std::vector<Segment> genRandom(int n, int k = 0);
std::vector<Segment> genFixed(int n, double r, int k = 0);
std::vector<Segment> readConsole();
std::vector<Segment> readFile(const std::string& filename);