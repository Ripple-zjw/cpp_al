#include "spiral_traversal.hpp"
#include <iostream>
#include <iomanip>

// 打印矩阵
template <typename T>
void printMatrix(const std::vector<std::vector<T>>& m) {
    for (auto& row : m) {
        for (auto& v : row) std::cout << std::setw(3) << v;
        std::cout << "\n";
    }
}

int main() {
    // 5×5 整数矩阵
    std::vector<std::vector<int>> mat = {
        {  1,  2,  3,  4,  5 },
        {  6,  7,  8,  9, 10 },
        { 11, 12, 13, 14, 15 },
        { 16, 17, 18, 19, 20 },
        { 21, 22, 23, 24, 25 },
    };

    std::cout << "原始矩阵:\n";
    printMatrix(mat);

    // ── 1. callback 版（顺时针），打印坐标
    std::cout << "\n[顺时针] 带坐标遍历:\n";
    spiralTraverse<int>(
        mat,
        [](const int& v, int r, int c, int level) {
            std::cout << "  (" << r << "," << c << ")=" << v << " (level: " << level << ")\n";
        },
        SpiralDirection::Clockwise);

    // ── 2. 便利版：直接拿到有序列表
    std::cout << "\n[顺时针] spiralOrder 结果: ";
    for (int v : spiralOrder(mat, SpiralDirection::Clockwise))
        std::cout << v << " ";
    std::cout << "\n";

    std::cout << "\n[逆时针] spiralOrder 结果: ";
    for (int v : spiralOrder(mat, SpiralDirection::CounterClockwise))
        std::cout << v << " ";
    std::cout << "\n";

    // ── 3. 非方阵演示（3×5）
    std::vector<std::vector<int>> rect = {
        { 1, 2, 3, 4, 5 },
        { 6, 7, 8, 9,10 },
        {11,12,13,14,15 },
    };
    std::cout << "\n非方阵 3×5 [顺时针]: ";
    for (int v : spiralOrder(rect)) std::cout << v << " ";
    std::cout << "\n";

    std::cout << "非方阵 3×5 [逆时针]: ";
    for (int v : spiralOrder(rect, SpiralDirection::CounterClockwise))
        std::cout << v << " ";
    std::cout << "\n";

    // ── 4. 模板泛型：char 矩阵
    std::vector<std::vector<char>> chars = {
        {'A','B','C'},
        {'D','E','F'},
        {'G','H','I'},
    };
    std::cout << "\nchar 矩阵 [顺时针]: ";
    for (char c : spiralOrder(chars)) std::cout << c << " ";
    std::cout << "\n";

    return 0;
}
