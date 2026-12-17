#pragma once

#include "pixel.hpp"

#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/imgcodecs.hpp>

class Picture {
public:    
    // Пиксель в строке y и столбце x лежит по индексу y * width + x.
    std::vector<Pixel> pixels;

    int width;
    int height;

    Picture(const std::string& path) {
        const cv::Mat image = cv::imread(path);

        if (image.empty()) {
            throw std::runtime_error("Не удалось открыть изображение: " + path);
        }

        width = image.cols;
        height = image.rows;

        for (int y = 0; y < height; ++y) {
            const cv::Vec3b* row = image.ptr<cv::Vec3b>(y);
            for (int x = 0; x < width; ++x) {
                const cv::Vec3b& bgr = row[x];

                Pixel pixel;
                pixel.red = bgr[2];
                pixel.green = bgr[1];
                pixel.blue = bgr[0];

                pixels.push_back(pixel);
            }
        }
    }


};
