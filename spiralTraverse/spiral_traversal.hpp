#pragma once
#include <vector>
#include <functional>
#include <algorithm> 
#include <stdexcept>

enum class SpiralDirection { Clockwise, CounterClockwise };

template <typename T>
void spiralTraverse(
    const std::vector<std::vector<T>>& matrix,
    std::function<void(const T&, int /*row*/, int /*col*/, int /*level*/)> callback,
    SpiralDirection dir = SpiralDirection::Clockwise)
{
    if (matrix.empty() || matrix[0].empty()) return;

    int top    = 0;
    int bottom = static_cast<int>(matrix.size()) - 1;
    int left   = 0;
    int right  = static_cast<int>(matrix[0].size()) - 1;

    // ── 顺时针：右 → 下 → 左 → 上
    auto clockwise = [&]() {
        int level = 0;
        while (top <= bottom && left <= right) {
            // → 上边，从左到右
            for (int c = left; c <= right; ++c)
                callback(matrix[top][c], top, c, level);
            ++top;

            // ↓ 右边，从上到下
            for (int r = top; r <= bottom; ++r)
                callback(matrix[r][right], r, right, level);
            --right;

            // ← 下边，从右到左
            if (top <= bottom) {
                for (int c = right; c >= left; --c)
                    callback(matrix[bottom][c], bottom, c, level);
                --bottom;
            }

            // ↑ 左边，从下到上
            if (left <= right) {
                for (int r = bottom; r >= top; --r)
                    callback(matrix[r][left], r, left, level);
                ++left;
            }

            level ++ ;
        }
    };

    // ── 逆时针：下 → 右 → 上 → 左
    auto counterClockwise = [&]() {
        int level = 0;
        while (top <= bottom && left <= right) {
            // ↓ 左边，从上到下
            for (int r = top; r <= bottom; ++r)
                callback(matrix[r][left], r, left, level);
            ++left;

            // → 下边，从左到右
            for (int c = left; c <= right; ++c)
                callback(matrix[bottom][c], bottom, c, level);
            --bottom;

            // ↑ 右边，从下到上
            if (left <= right) {
                for (int r = bottom; r >= top; --r)
                    callback(matrix[r][right], r, right, level);
                --right;
            }

            // ← 上边，从右到左
            if (top <= bottom) {
                for (int c = right; c >= left; --c)
                    callback(matrix[top][c], top, c, level);
                ++top;
            }

            level ++ ;
        }
    };

    if (dir == SpiralDirection::Clockwise)
        clockwise();
    else
        counterClockwise();
}

// ──────────────────────────────────────────────────────────
//  便利重载：直接返回按螺旋顺序排列的元素列表
// ──────────────────────────────────────────────────────────
template <typename T>
std::vector<T> spiralOrder(
    const std::vector<std::vector<T>>& matrix,
    SpiralDirection dir = SpiralDirection::Clockwise)
{
    std::vector<T> result;
    result.reserve(matrix.size() * (matrix.empty() ? 0 : matrix[0].size()));
    spiralTraverse<T>(
        matrix,
        [&](const T& val, int, int, int) { result.push_back(val); },
        dir);
    return result;
}

template <typename T>
std::vector<std::vector<T>> spiralOrderByLevel(
    const std::vector<std::vector<T>>& matrix,
    SpiralDirection dir = SpiralDirection::Clockwise)
{
    int n = matrix.size(), m = matrix[0].size();
    int len = (std::min(n, m) + 1) / 2;
    std::vector<std::vector<T>> result(len);
    spiralTraverse<T>(
        matrix,
        [&](const T& val, int row, int col, int level) { 
            if (level < 0 || level >= len) {
                throw std::out_of_range("level 超出范围");
                return;
            }
            result[level].push_back(val);
        },
        dir);
    return result;
}