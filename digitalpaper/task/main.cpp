#include <iostream>
#include <filesystem>
#include <opencv2/opencv.hpp>
#include "digpaper/FeatureExtractor/FeatureExtractor.h"
#include "digpaper/Optimizer/Optimizer.h"
#include "digpaper/Mesh/Mesh.h"
#include "digpaper/Dewarper/Dewarper.h"
#include "digpaper/Utils/Utils.h"
#include "digpaper/Metrics/Metrics.h"

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Error: Invalid number of arguments." << std::endl;
        std::cerr << "Usage: " << argv[0] << " <input_path> <output_path>" << std::endl;
        return -1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = argv[2];

    cv::Mat image = cv::imread(inputPath);
    if (image.empty()) {
        std::cerr << "Error: Could not open or find the image at: " << inputPath << std::endl;
        return -1;
    }

    std::vector<cv::Point2f> t, b, l, r;
    int targetW = 1000;
    int targetH = 1400;

    if (!dp::FeatureExtractor::getDocumentCurves(image, t, b, l, r)) {
        std::cerr << "Error: Document boundaries not detected!" << std::endl;
        return -1;
    }

    dp::GeometryMetrics::printReport(t, b, l, r, "Original");

    dp::Mesh mesh = dp::Optimizer::generateMesh(t, b, l, r, 25, 25, targetW, targetH);
    cv::Mat flatDoc = dp::Dewarper::warp(image, mesh, targetW, targetH);
    cv::Mat enhancedDoc = dp::Utils::enhanceDocument(flatDoc, true);

    fs::path outFilePath(outputPath);

    if (outFilePath.has_parent_path() && !fs::exists(outFilePath.parent_path())) {
        std::cout << "Creating directory: " << outFilePath.parent_path() << std::endl;
        fs::create_directories(outFilePath.parent_path());
    }

    if (cv::imwrite(outputPath, enhancedDoc)) {
        std::cout << outputPath << std::endl;
    } else {
        std::cerr << "Error: Failed to save image. Check folder permissions." << std::endl;
    }

    std::vector<cv::Point2f> tRes, bRes, lRes, rRes;
    cv::Mat scanWithBorder;
    cv::copyMakeBorder(enhancedDoc, scanWithBorder, 10, 10, 10, 10, cv::BORDER_CONSTANT, cv::Scalar(0, 0, 0));

    if (dp::FeatureExtractor::getDocumentCurves(scanWithBorder, tRes, bRes, lRes, rRes)) {
        dp::GeometryMetrics::printReport(tRes, bRes, lRes, rRes, "Final Scan");

        cv::Mat debugImg = scanWithBorder.clone();
        for (const auto& p : tRes) cv::circle(debugImg, p, 2, cv::Scalar(0, 0, 255), -1);
        for (const auto& p : bRes) cv::circle(debugImg, p, 2, cv::Scalar(255, 0, 0), -1);
        for (const auto& p : lRes) cv::circle(debugImg, p, 2, cv::Scalar(0, 255, 0), -1);
        for (const auto& p : rRes) cv::circle(debugImg, p, 2, cv::Scalar(0, 255, 255), -1);

        fs::path debugPath = outFilePath.parent_path() / "debug_contours.jpg";
        cv::imwrite(debugPath.string(), debugImg);
    }

    return 0;
}