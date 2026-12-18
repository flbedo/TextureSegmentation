#include "analysis.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

std::vector<unsigned char> makeGrayscale(const Picture& picture) {
    std::vector<unsigned char> grayscale;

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

    std::vector<Cell> cells;
    for (int y = 0; y < height;) {
        int cellHeight = std::min(cellSize, height - y);
        for (int x = 0; x < width;) {
            int cellWidth = std::min(cellSize, width - x);
            Cell cell(x, y, cellWidth, cellHeight);
            cells.push_back(cell);
            x += cellWidth;
        }
        y += cellHeight;
    }

    return cells;
}

static std::array<double, 8> makeCellPoint(const Cell& cell,
                                          const std::array<double, 8>& weights) {
    const MeanColor color = cell.meanColor();
    std::array<double, 8> point = {
        color.red, color.green, color.blue, -1, -1, -1, -1, -1
    };

    point[3] = cell.brightness();
    // подогнал в диапазон 0-255, прост для красоты, ибо я художник, я так вижу
    if (cell.hasTextureValues()) {
        point[4] = cell.contrast() / 255;
        point[5] = cell.homogeneity() * 255;
        point[6] = cell.energy() * 255;
    }
    if (cell.hasCorrelation()) {
        point[7] = (cell.correlation() + 1) * 127.5;
    }
    for (std::size_t i = 0; i < point.size(); ++i) {
        if (point[i] != -1) {
            point[i] = std::clamp(point[i], 0.0, 255.0) * weights[i];
        }
    }

    return point;
}

static double squaredDistance(const std::array<double, 8>& first, const std::array<double, 8>& second) {
    double distance = 0;
    for (std::size_t i = 0; i < first.size(); ++i) {
        if (first[i] != -1 && second[i] != -1) {
            const double difference = first[i] - second[i];
            distance += difference * difference;
        }
    }
    return distance;
}

std::vector<int> groupCells(const std::vector<Cell>& cells, double radius,
                            const std::array<double, 8>& weights) {

    std::vector<std::array<double, 8>> points(cells.size());
    for (std::size_t i = 0; i < cells.size(); ++i) {
        points[i] = makeCellPoint(cells[i], weights);
    }
    
    const double squaredRadius = radius * radius;
    std::vector<int> groups(points.size(), 0);

    std::vector<std::size_t> unassigned(points.size());
    for (std::size_t i = 0; i < points.size(); ++i) {
        unassigned[i] = i;
    }

    int groupNumber = 0;

    for (std::size_t baseDot = 0; baseDot < points.size() && !unassigned.empty(); ++baseDot) {
        if (groups[baseDot] != 0) {
            continue;
        }

        ++groupNumber;
        groups[baseDot] = groupNumber;
        std::vector<std::size_t> queue{baseDot};
        
        std::cout << "Группа " << groupNumber << ", базовая точка " << baseDot << ':';
        for (double value : points[baseDot]) {
            std::cout << ' ' << value;
        }
        std::cout << '\n';

        const auto baseDotPosition = std::find(unassigned.begin(), unassigned.end(), baseDot);
        *baseDotPosition = unassigned.back();
        unassigned.pop_back();

        for (std::size_t i = 0; i < queue.size() && !unassigned.empty(); ++i) {
            const std::size_t currentDot = queue[i];

            for (std::size_t j = 0; j < unassigned.size();) {
                const std::size_t candidateDot = unassigned[j];
                if (squaredDistance(points[currentDot], points[candidateDot]) <= squaredRadius) {
                    groups[candidateDot] = groupNumber;
                    queue.push_back(candidateDot);
                    unassigned[j] = unassigned.back();
                    unassigned.pop_back();
                } else {
                    ++j;
                }
            }
        }
    }

    return groups;
}

static std::array<double, 8> meanCellPoint(const std::vector<Cell>& cells,
                                          const std::array<double, 8>& weights) {
    std::array<double, 8> sums{};
    std::array<std::size_t, 8> counts{};

    for (const Cell& cell : cells) {
        const std::array<double, 8> point = makeCellPoint(cell, weights);
        for (std::size_t i = 0; i < point.size(); ++i) {
            if (point[i] != -1) {
                sums[i] += point[i];
                ++counts[i];
            }
        }
    }

    std::array<double, 8> mean{};
    for (std::size_t i = 0; i < mean.size(); ++i) {
        mean[i] = counts[i] == 0 ? -1 : sums[i] / counts[i];
    }
    return mean;
}

std::vector<int> classifyCells(const std::vector<Cell>& cells,
                               const std::vector<std::vector<Cell>>& references,
                               double radius,
                               const std::array<double, 8>& weights) {

    if (references.empty()) {
        throw std::invalid_argument("Для классификации нужен хотя бы один эталон.");
    }

    std::vector<std::array<double, 8>> referencePoints(references.size());

    for (std::size_t referenceIndex = 0; referenceIndex < references.size(); ++referenceIndex) {
        referencePoints[referenceIndex] = meanCellPoint(references[referenceIndex], weights);
        
        std::cout << "Группа " << referenceIndex + 1 << ", точка эталона:";
        for (double value : referencePoints[referenceIndex]) {
            std::cout << ' ' << value;
        }
        std::cout << '\n';
    }

    const double squaredRadius = radius * radius;
    const int leftGroup = static_cast<int>(referencePoints.size()) + 1; // условная левая группа

    std::vector<int> groups(cells.size(), leftGroup);
    for (std::size_t i = 0; i < cells.size(); ++i) {
        const std::array<double, 8> point = makeCellPoint(cells[i], weights);
        for (std::size_t referenceIndex = 0; referenceIndex < referencePoints.size(); ++referenceIndex) {
            if (squaredDistance(point, referencePoints[referenceIndex]) <= squaredRadius) {
                
                if (groups[i] != leftGroup) {
                    groups[i] = leftGroup;
                    break;
                }

                groups[i] = static_cast<int>(referenceIndex + 1);
            }
        }
    }
    return groups;
}
