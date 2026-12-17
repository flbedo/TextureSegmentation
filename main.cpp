#include "analysis.hpp"
#include "render.hpp"

#include <algorithm>
#include <cmath>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

// Путь к фото задаётся относительно каталога запуска. Сторона ячейки указана в пикселях.
int main() {
    const std::string imagePath = "demo/wall.png";
    const std::string groupsImagePath = "demo/groups.png";
    try {
        const Picture picture(imagePath);
        const int shorterSide = std::min(picture.width, picture.height);
        // const int cellSize = std::max(4, static_cast<int>(shorterSide / 100.0 + 0.5));
        // const double radius = 13.5 * std::sqrt(8.0);
        const int cellSize = 6;
        const double radius = 6;

        const std::vector<unsigned char> grayscale = makeGrayscale(picture);

        std::vector<Cell> cells = splitIntoCells(picture.width, picture.height, cellSize);
        for (Cell& cell : cells) {
            cell.calculate(picture, grayscale);
        }

        const std::vector<int> groups = groupCells(cells, radius);
        saveGroupImage(groupsImagePath, picture.width, picture.height, cells, groups);

        const int groupCount = *std::max_element(groups.begin(), groups.end());

        std::vector<int> cellsPerGroup(groupCount + 1, 0);
        for (int group : groups) {
            ++cellsPerGroup[group];
        }

        std::cout << "Изображение: " << picture.width << "x" << picture.height << '\n';
        std::cout << "Значений яркости: " << grayscale.size() << '\n';
        std::cout << "Ячеек: " << cells.size() << '\n';
        std::cout << "Групп: " << groupCount << '\n';
        for (int group = 1; group <= groupCount; ++group) {
            std::cout << "Группа " << group << ": " << cellsPerGroup[group] << " ячеек\n";
        }
        std::cout << "Карта групп: " << groupsImagePath << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
