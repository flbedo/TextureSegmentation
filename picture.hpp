#pragma once

#include "pixel.hpp"

#include <string>
#include <vector>

class Picture {
public:
    // Вход: путь к файлу изображения.
    // Читает изображение через OpenCV и копирует пиксели по строкам в порядке слева направо.
    // Результат: объект с вектором пикселей и разрешением. При ошибке чтения бросает исключение.
    Picture(const std::string& path);

    // Пиксель в строке y и столбце x лежит по индексу y * width + x.
    std::vector<Pixel> pixels;

    int width;
    int height;
};
