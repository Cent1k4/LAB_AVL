#include <iostream>
#include <fstream>
#include <chrono>
#include <vector>
#include <string>
#include <utility>
#include "../structure/geometry.h"
#include "../simple_algorithm/simple_algorithm.h"
#include "../algorithm_AVL/algorithm_AVL.h"
#include "../generator/generator.h"


void measureBoth(const std::vector<Segment>& segs, double& t1, double& t2) {
    auto s1 = std::chrono::high_resolution_clock::now();
    findIntersectionNaive(segs);
    auto e1 = std::chrono::high_resolution_clock::now();
    t1 = std::chrono::duration<double>(e1 - s1).count();

    auto s2 = std::chrono::high_resolution_clock::now();
    findIntersectionAVL(segs);
    auto e2 = std::chrono::high_resolution_clock::now();
    t2 = std::chrono::duration<double>(e2 - s2).count();
}

void printResult(const std::string& algoName,
    const std::vector<Segment>& segs,
    std::pair<int, int> res) {
    std::cout << algoName << ": ";
    if (res.first == -1) {
        std::cout << "no intersecting segments found.\n";
    }
    else {
        const Segment& a = segs[res.first];
        const Segment& b = segs[res.second];
        std::cout << "intersection found!\n"
            << "  Segment #" << a.id << ": (" << a.p1.x << ", " << a.p1.y
            << ") - (" << a.p2.x << ", " << a.p2.y << ")\n"
            << "  Segment #" << b.id << ": (" << b.p1.x << ", " << b.p1.y
            << ") - (" << b.p2.x << ", " << b.p2.y << ")\n";
    }
}

void runAllExperiments() {
    double t1, t2;

    std::ofstream f1("exp_3_1.csv");
    f1 << "n,T1,T2\n";
    for (int n = 1; n <= 10001; n += 100) {
        auto segs = genRandom(n, 0);
        measureBoth(segs, t1, t2);
        f1 << n << "," << t1 << "," << t2 << "\n";
    }
    f1.close();

    std::ofstream f2("exp_3_2.csv");
    f2 << "k,T1,T2\n";
    for (int k = 1; k <= 10001; k += 100) {
        auto segs = genRandom(10003, k);
        measureBoth(segs, t1, t2);
        f2 << k << "," << t1 << "," << t2 << "\n";
    }
    f2.close();

    std::ofstream f3("exp_3_3.csv");
    f3 << "n,T1,T2\n";
    for (int n = 1; n <= 10001; n += 100) {
        auto segs = genFixed(n, 0.001, 0);
        measureBoth(segs, t1, t2);
        f3 << n << "," << t1 << "," << t2 << "\n";
    }
    f3.close();

    std::ofstream f4("exp_3_4.csv");
    f4 << "r,T1,T2\n";
    for (int step = 1; step <= 100; step++) {
        double r = step * 0.0001;
        auto segs = genFixed(10000, r, 0);
        measureBoth(segs, t1, t2);
        f4 << r << "," << t1 << "," << t2 << "\n";
    }
    f4.close();

    std::cout << "Done!\n";
}

int main() {
    std::cout << "1 - Random segments [0, 1]x[0, 1]\n";
    std::cout << "2 - Fixed length r\n";
    std::cout << "3 - Read from console\n";
    std::cout << "4 - Run all experiments (3.1 - 3.4) to CSV\n";
    std::cout << "5 - Read from file\n";
    std::cout << "Choice: ";

    int choice;
    std::cin >> choice;

    if (choice == 4) {
        runAllExperiments();
        return 0;
    }

    std::vector<Segment> segs;
    if (choice == 1) {
        int n, k;
        std::cout << "n, k (0 for pure random): ";
        std::cin >> n >> k;
        segs = genRandom(n, k);
    }
    else if (choice == 2) {
        int n, k;
        double r;
        std::cout << "n, r, k (0 for pure random): ";
        std::cin >> n >> r >> k;
        segs = genFixed(n, r, k);
    }
    else if (choice == 3) {
        segs = readConsole();
    }
    else if (choice == 5) {
        std::string filename;
        std::cout << "File path: ";
        std::cin >> filename;
        segs = readFile(filename);
    }

    if (segs.empty()) {
        std::cout << "No segments to process.\n";
        return 0;
    }

    auto s1 = std::chrono::high_resolution_clock::now();
    auto res1 = findIntersectionNaive(segs);
    auto e1 = std::chrono::high_resolution_clock::now();
    double t1 = std::chrono::duration<double>(e1 - s1).count();

    auto s2 = std::chrono::high_resolution_clock::now();
    auto res2 = findIntersectionAVL(segs);
    auto e2 = std::chrono::high_resolution_clock::now();
    double t2 = std::chrono::duration<double>(e2 - s2).count();

    std::cout << "\n";
    printResult("Naive algorithm", segs, res1);
    printResult("AVL sweep-line", segs, res2);

    std::cout << "\nT1 (Naive) = " << t1 << " s\n";
    std::cout << "T2 (AVL)   = " << t2 << " s\n";

    return 0;
}