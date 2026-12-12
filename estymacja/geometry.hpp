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

struct IsometricTransformationResult
{
    Eigen::Matrix4d transformationMatrix{Eigen::Matrix4d::Identity()};
    double tx{0.0}, ty{0.0}, tz{0.0};
    double roll{0.0}, pitch{0.0}, yaw{0.0};
    double rms{0.0};
    std::vector<double> residuals{};
};

using PointsIn3D = std::vector<Point3d>;

PointsIn3D readPointsIn3DFromFile(const std::filesystem::path pathToFile);
std::vector<std::vector<double>> readDataOfPoints(const std::filesystem::path& pathToFile);

Eigen::Matrix3Xd pointsToEigenMatrix(const PointsIn3D& points);
std::optional<PlaneEstimationResult> estimatePlaneSVD(const PointsIn3D& points);
std::optional<IsometricTransformationResult> estimateIsometricTransformation(const PointsIn3D& sourcePoints, const PointsIn3D& targetPoints);



}