#pragma once

#include <vector>
#include <filesystem>
#include <Eigen/Dense>
#include <optional>

namespace geometry
{

struct Point3d
{
    double x{0.0};
    double y{0.0};
    double z{0.0};
};


struct PlaneEstimationResult
{
    double a{0.0};
    double b{0.0};
    double c{0.0};
    double d{0.0};
    double rms{0.0};
    std::vector<double> residuals{};
};

using PointsIn3D = std::vector<Point3d>;

PointsIn3D readPointsIn3DFromFile(const std::filesystem::path pathToFile);
std::vector<std::vector<double>> readDataOfPoints(const std::filesystem::path& pathToFile);

Eigen::Matrix3Xd pointsToEigenMatrix(const PointsIn3D& points);
std::optional<PlaneEstimationResult> estimatePlaneSVD(const PointsIn3D& points);



}