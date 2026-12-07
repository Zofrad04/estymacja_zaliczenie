#include <iostream>

#include <array>
#include <filesystem>
#include <fstream>
#include <Eigen/Dense>

#include "geometry.hpp"

int main()
{

    std::string wybor;

    std::cout << "Ktora estymacje chcesz wybrac: a) estymacje plaszczyzny, czy b) estymacje transformacji izometrycznej?\n";
    std::cin >> wybor;

    while(wybor!="a" && wybor!="b")
    {
        std::cout <<"Wybierz prawidlowa opcje!\n";
        std::cin >> wybor;
    }


    const std::filesystem::path sourceDir{std::filesystem::path(__FILE__).parent_path()};

    if(wybor=="a")
    {
        std::string nazwaSurface;
        std::cout << "Podaj nazwe pliku:\n";
        std::cin >> nazwaSurface;

        //wczytanie punktow z pliku
        const std::filesystem::path pathToSurface{sourceDir / nazwaSurface};
        const auto surface {geometry::readPointsIn3DFromFile(pathToSurface)};
        std::cout << surface.size() << std::endl;

        // ESTYMACJA PLASZCZYZNY
        // zamiana wektora na macierz Eigen
        Eigen::Matrix3Xd mat(3, surface.size());
        for (size_t i = 0; i < surface.size(); ++i) {
            mat.col(i) << surface[i].x, surface[i].y, surface[i].z;
        }
        //std::cout << "Wspolrzedne punktow powierzchni:\n" << mat << std::endl;


    }
    else
    {
        std::string nazwaSource;
        std::cout << "Podaj nazwe pliku source:\n";
        std::cin >> nazwaSource;

        std::string nazwaTarget;
        std::cout << "Podaj nazwe pliku target:\n";
        std::cin >> nazwaTarget;

        const std::filesystem::path pathToSource{sourceDir / nazwaSource};
        const auto source {geometry::readPointsIn3DFromFile(pathToSource)};
        std::cout << source.size() << std::endl;

        const std::filesystem::path pathToTarget{sourceDir / nazwaTarget};
        const auto target {geometry::readPointsIn3DFromFile(pathToTarget)};
        std::cout << target.size() << std::endl;

    }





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