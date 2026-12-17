#include "generator.h"
#include <cstdlib>
#include <iostream>
#include <fstream>


double randNum(double a, double b) {
    return a + (b - a) * (rand() / (double)RAND_MAX);
}

std::vector<Segment> genRandom(int n, int k) {
    std::vector<Segment> segs;

    if (k == 0) {
        for (int i = 0; i < n; i++) {
            Point p1 = { randNum(0, 1), randNum(0, 1) };
            Point p2 = { randNum(0, 1), randNum(0, 1) };
            segs.push_back({ p1, p2, i });
        }
    }
    else {
        for (int i = 0; i < k; i++) {
            double y = 0.8 * (i + 1) / (k + 1);
            segs.push_back({ {0.1, y}, {0.9, y}, i });
        }
        for (int i = k; i < n; i++) {
            double a = randNum(0, 3.14);
            double dx = 0.05 * cos(a);
            double dy = 0.05 * sin(a);
            segs.push_back({ {0.5 - dx, 0.92 - dy}, {0.5 + dx, 0.92 + dy}, i });
        }
    }
    return segs;
}

std::vector<Segment> genFixed(int n, double r, int k) {
    std::vector<Segment> segs;

    if (k == 0) {
        for (int i = 0; i < n; i++) {
            double cx = randNum(0, 1);
            double cy = randNum(0, 1);
            double a = randNum(0, 6.28);
            double dx = (r / 2) * cos(a);
            double dy = (r / 2) * sin(a);
            segs.push_back({ {cx - dx, cy - dy}, {cx + dx, cy + dy}, i });
        }
    }
    else {
        for (int i = 0; i < k; i++) {
            double y = 0.8 * (i + 1) / (k + 1);
            segs.push_back({ {0.5 - r / 2, y}, {0.5 + r / 2, y}, i });
        }
        for (int i = k; i < n; i++) {
            double a = randNum(0, 3.14);
            double dx = (r / 2) * cos(a);
            double dy = (r / 2) * sin(a);
            segs.push_back({ {0.5 - dx, 0.92 - dy}, {0.5 + dx, 0.92 + dy}, i });
        }
    }
    return segs;
}

std::vector<Segment> readConsole() {
    int n;
    std::cout << "n = ";
    std::cin >> n;
    std::vector<Segment> segs;
    for (int i = 0; i < n; i++) {
        double x1, y1, x2, y2;
        std::cin >> x1 >> y1 >> x2 >> y2;
        segs.push_back({ {x1, y1}, {x2, y2}, i });
    }
    return segs;
}

std::vector<Segment> readFile(const std::string& filename) {
    std::vector<Segment> segs;
    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "Не удалось открыть файл: " << filename << "\n";
        return segs;
    }

    double x1, y1, x2, y2;
    int id = 0;
    while (in >> x1 >> y1 >> x2 >> y2) {
        segs.push_back({ {x1, y1}, {x2, y2}, id++ });
    }
    return segs;
}