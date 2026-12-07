#include <iostream>

#include <array>
#include <filesystem>
#include <fstream>

#include "geometry.hpp"

int main()
{
    //odczytanie
    const std::filesystem::path sourceDir{std::filesystem::path(__FILE__).parent_path()};
    const std::filesystem::path pathToSurface{sourceDir / "plaszczyzna.txt"};
    const auto surface {geometry::readPointsIn3DFromFile(pathToSurface)};
    std::cout << surface.size() << std::endl;








    // wyniki i raport
    const std::filesystem::path outputPath{sourceDir / "wyniki.txt"};
    std::ofstream outFile{outputPath, std::ios::out | std::ios::trunc};

    // if (outFile.is_open())
    // {
    //     outFile << "PARAMETRY REGRESJI LINIOWEJ\n";
    //     outFile << "Slope (a): " << a << "\n";
    //     outFile << "Intercept (b): " << b << "\n";
    //     outFile << "RMSE: " << rmse << "\n\n";

    //     outFile << "WARTOSCI ODCHYLEK\n";
    //     for (size_t i = 0; i < odleglosci.size(); ++i)
    //     {
    //         outFile << "Punkt " << i + 1 << ": " << odleglosci[i] << "\n";
    //     }

    //     outFile.close();
    //     std::cout << "Zapisano wyniki do pliku: " << outputPath << std::endl;
    // }
    // else
    // {
    //     std::cerr << "Nie udalo sie otworzyc pliku do zapisu!" << std::endl;
    // }
    return EXIT_SUCCESS;
}