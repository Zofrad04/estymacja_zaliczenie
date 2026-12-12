#include "geometry.hpp"

#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <cmath>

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

        for (std::string entry; std::getline(dataRecord, entry, ' ');)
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




Eigen::Matrix3Xd pointsToEigenMatrix(const PointsIn3D& points)
{
    Eigen::Matrix3Xd mat(3, points.size());
    for (size_t i = 0; i < points.size(); ++i) {
        mat.col(i) << points[i].x,points[i].y, points[i].z;
    }
    return mat;
}



// PRZYKŁAD A  

std::optional<PlaneEstimationResult> estimatePlaneSVD(const PointsIn3D& points)
{
    // sprawdzenie, czy można wyznaczyć płaszczyznę
    if (points.size()<3)
    {
        return std::nullopt;
    }
    
    // Zmiana wektora na macierz Eigen 
    const Eigen::Matrix3Xd pointsMatrix{pointsToEigenMatrix(points)};

    // Wyznaczenie środka ciężkości i wycentrowanie punktów
    const Eigen::Vector3d centroid{pointsMatrix.rowwise().mean()};
    const Eigen::Matrix3Xd centeredPoints{pointsMatrix.colwise() - centroid};    //różnica punktów i centroidu

    // Wyznaczenie wektora normalnego przy pomocy SVD
    const Eigen::JacobiSVD<Eigen::Matrix3Xd> svd{centeredPoints, Eigen::ComputeFullU};
    const Eigen::Vector3d normal{svd.matrixU().col(2)};

    // Parametr d - iloczyn skalarny, wzór ogólny płaszczyzny
    const double d{-normal.dot(centroid)};

    // Utworzenie wektora na odchyłki 0 - od razu rezerwacja miejsca w pamięci
    std::vector<double> residuals{};
    residuals.reserve(points.size());

    // Wyliczenie odchyłek
    double sumSquaredResiduals{0.0};
    for (Eigen::Index i{0}; i<pointsMatrix.cols(); ++i)
    {
        const double residual{normal.dot(pointsMatrix.col(i)) + d};
        residuals.push_back(residual);
        sumSquaredResiduals += residual * residual;
    }

    const double rms{std::sqrt(sumSquaredResiduals / points.size())};

    return PlaneEstimationResult{
        normal.x(),
        normal.y(),
        normal.z(),
        d,
        rms,
        std::move(residuals)
    };
}


// PRZYKŁAD B

std::optional<IsometricTransformationResult> estimateIsometricTransformation(const PointsIn3D& sourcePoints, const PointsIn3D& targetPoints)
{
    // sprawdzenie, czy można wyznaczyć transformację izometryczną
    if (sourcePoints.size()<3 || targetPoints.size()<3)
    {
        return std::nullopt;
    }

    if (sourcePoints.size() != targetPoints.size())
    {
        return std::nullopt;
    }
    
    // Zmiana wektorów na macierz Eigen 
    const Eigen::Matrix3Xd sourceMatrix{pointsToEigenMatrix(sourcePoints)};
    const Eigen::Matrix3Xd targetMatrix{pointsToEigenMatrix(targetPoints)};

    // Estymacja transformacji izometrycznej metodą Umeyamy
    const Eigen::Matrix4d transform{Eigen::umeyama(sourceMatrix, targetMatrix, false)};
    
    // Wyodrębnienie macierzy rotacji i wektora translacji
    const Eigen::Matrix3d rotation{transform.block<3, 3>(0, 0)};
    const Eigen::Vector3d translation{transform.block<3, 1>(0, 3)};
    
    // Wyznaczenie kątów Eulera w kolejności ZYX (roll, pitch, yaw) w kątach
    const Eigen::Vector3d eulerAngles{rotation.canonicalEulerAngles(2, 1, 0) * (180.0 / EIGEN_PI)};
    
    // Utworzenie wektora na odchyłki 0 - od razu rezerwacja miejsca w pamięci
    std::vector<double> residuals{};
    residuals.reserve(sourcePoints.size());

    // Wyliczenie odchyłek
    double sumSquaredResiduals{0.0};
    for (Eigen::Index i{0}; i<sourceMatrix.cols(); ++i)
    {
        const Eigen::Vector3d transformedPoint{rotation * sourceMatrix.col(i) + translation};
        const double residual{(transformedPoint - targetMatrix.col(i)).norm()};
        residuals.push_back(residual);
        sumSquaredResiduals += residual * residual;
    }

    const double rms{std::sqrt(sumSquaredResiduals / sourcePoints.size())};

    return IsometricTransformationResult{
        transform,
        translation.x(),
        translation.y(),
        translation.z(),
        eulerAngles[2],
        eulerAngles[1],
        eulerAngles[0],
        rms,
        std::move(residuals)
    };

}
}