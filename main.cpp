#include "analysis.hpp"
#include "render.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <exception>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string imageName;
    std::cout << "Имя файла в папке demo: ";
    std::cin >> imageName;
    const std::string groupsImagePath = "demo/groups.png";
    std::vector<std::filesystem::path> referencePaths;

    try {
        const Picture picture("demo/" + imageName + ".png");
        for (const std::filesystem::directory_entry& file :
            std::filesystem::directory_iterator("demo/references")) {
            referencePaths.push_back(file.path());
        }

        std::vector<std::vector<Cell>> references(referencePaths.size());

        char mode = '\0';
        double radius;
        double sharpness;
        int cellSize;
        std::array<double, 8> weights = {1, 1, 1, 1, 1, 1, 1, 1};
        const int shorterSide = std::min(picture.width, picture.height);

        std::cout << "Выберите режим работы (A - автоматический, M - механический, R - ручной, G - гибрид): ";
        std::cin >> mode;

        if (mode == 'M') {
            radius = 5;
            sharpness = 50.0;
        } else if (mode == 'R') {
            std::cout << "Радиус кластеризации: ";
            std::cin >> radius;

            std::cout << "Четкость кластеризации: ";
            std::cin >> sharpness;

            const double recommendedSize = std::max(4.0, std::round(shorterSide / sharpness));
            std::cout << "Размер ячейки (рекомендуем " << recommendedSize << "): ";
            std::cin >> cellSize;
        } else if (mode == 'A') {
            radius = 80;
            sharpness = 200.0;
        
        } else if (mode == 'G') {
            std::cout << "Радиус кластеризации: ";
            std::cin >> radius;

            std::cout << "Четкость кластеризации: ";
            std::cin >> sharpness;

            const double recommendedSize = std::max(4.0, std::round(shorterSide / sharpness));
            std::cout << "Размер ячейки (рекомендуем " << recommendedSize << "): ";
            std::cin >> cellSize;
        } else {
            std::cerr << "Выберите A, M или R.\n";
            return 1;
        }

        if (mode != 'R') {
            cellSize = std::max(4, static_cast<int>(shorterSide / sharpness + 0.5));
        }

        if (mode == 'R' || mode == 'G') {
            std::cout << "8 весов (R G B яркость контраст однородность энергия корреляция): ";
            for (double& weight : weights) {
                double value;
                std::cin >> value;
                if (value == -1) break;
                weight = value;
            }
        }

        for (std::size_t i = 0; i < referencePaths.size(); ++i) {
            const Picture referencePicture(referencePaths[i].string());
            const std::vector<unsigned char> referenceGray = makeGrayscale(referencePicture);

            references[i] = splitIntoCells(referencePicture.width, referencePicture.height, cellSize);
            for (Cell& cell : references[i]) {
                cell.calculate(referencePicture, referenceGray);
            }
        }

        const std::vector<unsigned char> grayscale = makeGrayscale(picture);

        std::vector<Cell> cells = splitIntoCells(picture.width, picture.height, cellSize);
        for (Cell& cell : cells) {
            cell.calculate(picture, grayscale);
        }

        std::vector<int> groups;
        if (mode == 'A' || mode == 'G') {
            groups = classifyCells(cells, references, radius, weights);
        } else if (mode == 'M' || mode == 'R'){
            groups = groupCells(cells, radius, weights);
        }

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
