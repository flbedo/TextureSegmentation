#pragma once

#include "cell.hpp"

#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include <opencv2/imgcodecs.hpp>

inline void saveGroupImage(const std::string& path, int width, int height,
                           const std::vector<Cell>& cells, const std::vector<int>& groups) {

    if (cells.size() != groups.size()) {
        throw std::invalid_argument("Количество ячеек и номеров групп не совпадает.");
    }

    const int channelLevels = 256;
    const int redPlace = channelLevels * channelLevels;
    const int colorCount = redPlace * channelLevels;
    const std::uint64_t colorMultiplier = 10368889; // нада нечетный, чтоб не делилось на 256

    cv::Mat image(height, width, CV_8UC3, cv::Scalar(0, 0, 0));
    for (std::size_t i = 0; i < cells.size(); ++i) {
        const Cell& cell = cells[i];

        const int group = groups[i];

        const std::uint64_t colorNumber = group * colorMultiplier % colorCount; // чисто рандом
        const unsigned char blue = colorNumber % channelLevels;
        const unsigned char green = colorNumber / channelLevels % channelLevels;
        const unsigned char red = colorNumber / redPlace;
        const cv::Vec3b color(blue, green, red);

        const int right = cell.x + cell.width;
        const int bottom = cell.y + cell.height;
        for (int y = cell.y; y < bottom; ++y) {
            cv::Vec3b* row = image.ptr<cv::Vec3b>(y);
            for (int x = cell.x; x < right; ++x) {
                row[x] = color;
            }
        }
    }

    if (!cv::imwrite(path, image)) {
        throw std::runtime_error("Не удалось сохранить карту групп: " + path);
    }
}
