#include "analysis.hpp"

#include <exception>
#include <iostream>
#include <string>

// Путь к фото задаётся относительно каталога запуска. Сторона ячейки указана в пикселях.
int main() {
    const std::string imagePath = "demo/texture-25x25.png";
    const int cellSize = 4;

    try {
        const Picture picture(imagePath);
        const auto grayscale = makeGrayscale(picture);
        auto cells = splitIntoCells(picture.width, picture.height, cellSize);
        for (Cell& cell : cells) {
            cell.calculate(picture, grayscale);
        }
        std::cout << "Изображение: " << picture.width << "×" << picture.height << '\n';
        std::cout << "Значений яркости: " << grayscale.size() << '\n';
        std::cout << "Ячеек: " << cells.size() << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
