#pragma once

#include "picture.hpp"

#include <cmath>
#include <cstddef>
#include <unordered_map>
#include <vector>

struct MeanColor {
    double red;
    double green;
    double blue;
};

class Cell {
private:
    MeanColor meanColor_{};
    double brightness_ = 0;
    double contrast_ = -1;
    double homogeneity_ = -1; // переводится как "однородность"
    double energy_ = -1;

public:
    int x;
    int y;
    int width;
    int height;

    Cell(int cellX, int cellY, int cellWidth, int cellHeight) {
        x = cellX;
        y = cellY;
        width = cellWidth;
        height = cellHeight;
    }

    MeanColor meanColor() const { return meanColor_; }
    double brightness() const { return brightness_; }
    double contrast() const { return contrast_; }
    double homogeneity() const { return homogeneity_; }
    double energy() const { return energy_; }

    bool hasTextureValues() const {
        return contrast_ != -1 && homogeneity_ != -1 && energy_ != -1;
    }

    void calculate(const Picture& picture, const std::vector<unsigned char>& grayscale) {
        const int brightnessLevels = 256;

        const int rowEnd = y + height;
        const int columnEnd = x + width;

        const int pixelCount = width * height;

        MeanColor colorSum{};
        double brightnessSum = 0;

        std::size_t pairCount = 0;
        std::unordered_map<int, std::size_t> pairCounts;

        for (int row = y; row < rowEnd; ++row) {
            const std::size_t absoluteY = static_cast<std::size_t>(row) * picture.width;
            for (int column = x; column < columnEnd; ++column) {
                const std::size_t index = absoluteY + column;

                const Pixel& pixel = picture.pixels[index];
                const int brightness = grayscale[index];
                
                colorSum.red += pixel.red;
                colorSum.green += pixel.green;
                colorSum.blue += pixel.blue;
                brightnessSum += brightness;

                const int pairRow = brightness * brightnessLevels;
                if (column + 1 < columnEnd) {
                    ++pairCounts[pairRow + grayscale[index + 1]];
                    ++pairCount;
                }
                if (row + 1 < rowEnd) {
                    ++pairCounts[pairRow + grayscale[index + picture.width]];
                    ++pairCount;
                }
            }
        }

        meanColor_.red = colorSum.red / pixelCount;
        meanColor_.green = colorSum.green / pixelCount;
        meanColor_.blue = colorSum.blue / pixelCount;
        brightness_ = brightnessSum / pixelCount;

        if (pairCount == 0) {
            contrast_ = -1;
            homogeneity_ = -1;
            energy_ = -1;
            return;
        }

        contrast_ = 0;
        homogeneity_ = 0;
        double squaredProbabilitySum = 0;
        for (const auto& pair : pairCounts) {
            const int first = pair.first / brightnessLevels;
            const int second = pair.first % brightnessLevels;
            const int difference = first - second;
            const int squaredDifference = difference * difference;
            const double probability = static_cast<double>(pair.second) / pairCount;

            contrast_ += probability * squaredDifference;
            homogeneity_ += probability / (1 + squaredDifference);
            squaredProbabilitySum += probability * probability;
        }
        energy_ = std::sqrt(squaredProbabilitySum);
    }
};
