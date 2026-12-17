#include "analysis.hpp"

#include <algorithm>
#include <stdexcept>

std::vector<unsigned char> makeGrayscale(const Picture& picture) {
    std::vector<unsigned char> grayscale;

    // Веса заданы в тысячных. Целочисленное деление отбрасывает дробную часть яркости.
    const int redWeight = 299;
    const int greenWeight = 587;
    const int blueWeight = 114;
    const int weightSum = 1000;

    for (const Pixel& pixel : picture.pixels) {
        int weightedSum = redWeight * pixel.red + greenWeight * pixel.green + blueWeight * pixel.blue;
        unsigned char brightness = weightedSum / weightSum;
        grayscale.push_back(brightness);
    }

    return grayscale;
}

std::vector<Cell> splitIntoCells(int width, int height, int cellSize) {
    if (cellSize <= 0) {
        throw std::invalid_argument("Размер ячейки должен быть положительным.");
    }

    std::vector<Cell> cells;
    for (int y = 0; y < height;) {
        // На краю берём меньшую из двух величин: сторону ячейки и остаток изображения.
        int cellHeight = std::min(cellSize, height - y);
        for (int x = 0; x < width;) {
            int cellWidth = std::min(cellSize, width - x);
            cells.push_back({x, y, cellWidth, cellHeight});
            x += cellWidth;
        }
        y += cellHeight;
    }

    return cells;
}
