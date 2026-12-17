#pragma once

#include "cell.hpp"
#include "picture.hpp"

#include <vector>

// Возвращает по одному байту яркости на пиксель в порядке Picture::pixels.
std::vector<unsigned char> makeGrayscale(const Picture& picture);

// Делит изображение на ячейки по cellSize пикселей и включает остатки у краёв.
// Возвращает границы ячеек слева направо и сверху вниз.
std::vector<Cell> splitIntoCells(int width, int height, int cellSize);

// Группирует рассчитанные ячейки по расстоянию между признаками в шкале 0–255.
// Возвращает номер группы каждой ячейки в исходном порядке. Номера начинаются с 1.
std::vector<int> groupCells(const std::vector<Cell>& cells, double radius);
