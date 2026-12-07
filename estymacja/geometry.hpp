#pragma once

#include <vector>
#include <filesystem>

namespace geometry
{

struct Point3d
{
    double x{0.0};
    double y{0.0};
    double z{0.0};
};

using PointsIn3D = std::vector<Point3d>;

PointsIn3D readPointsIn3DFromFile(const std::filesystem::path pathToFile);
std::vector<std::vector<double>> readDataOfPoints(const std::filesystem::path& pathToFile);


}