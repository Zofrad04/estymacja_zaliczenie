#include <iostream>

#include <array>
#include <filesystem>
#include <fstream>
#include <Eigen/Dense>
#include <iomanip>

#include "geometry.hpp"

int main()
{

    std::string choice;

    std::cout << "Ktora estymacje chcesz wybrac: a) estymacje plaszczyzny, czy b) estymacje transformacji izometrycznej?\n";
    std::cin >> choice;

    while(choice!="a" && choice!="b")
    {
        std::cout <<"Wybierz prawidlowa opcje!\n";
        std::cin >> choice;
    }


    const std::filesystem::path sourceDir{std::filesystem::path(__FILE__).parent_path()};

    if(choice=="a")
    {
        std::string surfaceFileName{};
        std::cout << "Podaj nazwe pliku:\n";
        std::cin >> surfaceFileName;

        //wczytanie punktow z pliku
        const std::filesystem::path pathToSurface{sourceDir / surfaceFileName};
        const auto surface {geometry::readPointsIn3DFromFile(pathToSurface)};
        std::cout << "Wczytano: " << surface.size() << " punktow\n";

        // ESTYMACJA PLASZCZYZNY
        const auto planeResult{geometry::estimatePlaneSVD(surface)};
        if (!planeResult.has_value())
        {
            std::cout << "Za malo punktow do estymacji plaszczyzny (minimum 3)\n";
            return EXIT_FAILURE;
        }

        const auto& result{planeResult.value()};
        std::cout << std::fixed << std::setprecision(6);
        std::cout << "A = " << result.a << ", B = " << result.b << ", C = " << result.c << ", D = " << result.d << "\n";
        std::cout << "RMS = " << result.rms << "\n";


        //zapis do pliku wyjściowego
        std::string outputFileName{};

        std::cout << "Nazwa pliku wyjsciowego:\n";
        std::cin >> outputFileName;

        const std::filesystem::path outputPath{sourceDir / outputFileName};
        std::ofstream outFile{outputPath, std::ios::out | std::ios::trunc};
        if (outFile.is_open())
        {
            outFile << std::fixed << std::setprecision(6);
            outFile << "A = " << result.a << "\n";
            outFile << "B = " << result.b << "\n";
            outFile << "C = " << result.c << "\n";
            outFile << "D = " << result.d << "\n";
            outFile << "RMS = " << result.rms << "\n\n";

            outFile << "Wartosci odchylek:\n";
            for (std::size_t i{0}; i<result.residuals.size(); ++i)
            {
                outFile << "Punkt " << i+1 << ": " << result.residuals[i] << "\n";
            }

            outFile.close();
            std::cout << "Zapisano wyniki do pliku: " << outputPath << "\n";
        }

    }
    else
    {
        std::string nazwaSource;
        std::cout << "Podaj nazwe pliku source:\n";
        std::cin >> nazwaSource;

        std::string nazwaTarget;
        std::cout << "Podaj nazwe pliku target:\n";
        std::cin >> nazwaTarget;

        //wczytanie punktow z plików
        const std::filesystem::path pathToSource{sourceDir / nazwaSource};
        const auto source {geometry::readPointsIn3DFromFile(pathToSource)};
        std::cout << "Wczytano: " << source.size() << " punktow zrodla\n";

        const std::filesystem::path pathToTarget{sourceDir / nazwaTarget};
        const auto target {geometry::readPointsIn3DFromFile(pathToTarget)};
        std::cout << "Wczytano: " << target.size() << " punktow celu\n";


        // ESTYMACJA TRANSFORMACJI IZOMETRYCZNEJ






        //zapis do pliku wyjściowego
        std::string outputFileName{};

        std::cout << "Nazwa pliku wyjsciowego:\n";
        std::cin >> outputFileName;

        const std::filesystem::path outputPath{sourceDir / outputFileName};
        std::ofstream outFile{outputPath, std::ios::out | std::ios::trunc};
        if (outFile.is_open())
        {

        }
        outFile.close();
        std::cout << "Zapisano wyniki do pliku: " << outputPath << "\n";

    }

    return EXIT_SUCCESS;
}