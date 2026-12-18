#pragma once

#include "cell.hpp"
#include "picture.hpp"

#include <array>
#include <vector>

// Возвращает по одному байту яркости на пиксель в порядке Picture::pixels.
std::vector<unsigned char> makeGrayscale(const Picture& picture);

// Делит изображение на ячейки по cellSize пикселей и включает остатки у краёв.
// Возвращает границы ячеек слева направо и сверху вниз.
std::vector<Cell> splitIntoCells(int width, int height, int cellSize);

// Группирует ячейки по расстоянию. Неотрицательные веса умножают признаки после приведения к 0–255.
// Возвращает номер группы каждой ячейки в исходном порядке. Номера начинаются с 1.
std::vector<int> groupCells(const std::vector<Cell>& cells, double radius,
                            const std::array<double, 8>& weights);

// Каждый элемент references содержит рассчитанные ячейки одного эталона.
// Номера эталонов начинаются с 1. При нескольких совпадениях или их отсутствии
// ячейка получает номер references.size() + 1.
std::vector<int> classifyCells(const std::vector<Cell>& cells,
                               const std::vector<std::vector<Cell>>& references,
                               double radius,
                               const std::array<double, 8>& weights = {1, 1, 1, 1, 1, 1, 1, 1});
