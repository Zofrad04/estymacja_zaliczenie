#include "geometry.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace geometry
{
PointsIn3D readPointsIn3DFromFile(const std::filesystem::path pathToFile)
{
    PointsIn3D points;
    const auto coordinatesOfAllPoints{readDataOfPoints(pathToFile)};
    for (const auto& coordinates: coordinatesOfAllPoints)
    {
        if (coordinates.size() != 3 )
        {
            throw std::runtime_error("Fatal Error. File with 3D point data is missformated");
        }

        points.push_back(Point3d{coordinates[0], coordinates[1], coordinates[2]});
    }
    return points;
}

std::vector<std::vector<double>> readDataOfPoints(const std::filesystem::path& pathToFile)
{
    if (!std::filesystem::exists(pathToFile))
    {
        throw std::invalid_argument("Fatal Error. File with point observations does not exist!");
    }

    std::ifstream file{pathToFile};
    if (!file.is_open())
    {
        throw std::runtime_error("Fatal Error. Could not open the point file.");
    }

    std::string header;
    std::getline(file, header, '\n');

    std::vector<std::vector<double>> coordinatesOfAllPoints;
    coordinatesOfAllPoints.reserve(1024);

    for (std::string line; std::getline(file, line, '\n');)
    {
        if (line.find_first_not_of(" \t\r\n") == std::string::npos)
        {
            continue;
        }

        std::istringstream dataRecord{line};
        std::vector<double> pointData;

        for (std::string entry; std::getline(dataRecord, entry, ',');)
        {
            if (entry.find_first_not_of(" \t\r\n") == std::string::npos)
            {
                continue;
            }

            pointData.push_back(std::stod(entry));
        }

        if (!pointData.empty())
        {
            coordinatesOfAllPoints.push_back(pointData);
        }
    }

    coordinatesOfAllPoints.shrink_to_fit();
    return coordinatesOfAllPoints;
}

}