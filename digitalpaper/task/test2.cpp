#include <iostream>
#include <opencv2/opencv.hpp>
#include "digpaper/FeatureExtractor/FeatureExtractor.h"
#include "digpaper/Optimizer//Optimizer.h"
#include "digpaper/Mesh/Mesh.h"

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
        std::cerr << " Error " << inputPath << std::endl;
        return -1;
    }

    std::vector<cv::Point2f> top, bottom, left, right;
    bool success = dp::FeatureExtractor::getDocumentCurves(image, top, bottom, left, right);

    if (!success) {
        std::cerr << "Error" << std::endl;
        return -1;
    }

    int gridR = 20;
    int gridC = 20;
    int outW = 800;
    int outH = 1131;

    dp::Mesh mesh = dp::Optimizer::generateMesh(top, bottom, left, right, gridR, gridC, outW, outH);

    cv::Mat viz = image.clone();

    for (const auto& tri : mesh.triangles) {
        cv::Point2f p1 = mesh.srcNodes[tri.v1];
        cv::Point2f p2 = mesh.srcNodes[tri.v2];
        cv::Point2f p3 = mesh.srcNodes[tri.v3];

        cv::line(viz, p1, p2, cv::Scalar(255, 100, 0), 1, cv::LINE_AA);
        cv::line(viz, p2, p3, cv::Scalar(255, 100, 0), 1, cv::LINE_AA);
        cv::line(viz, p3, p1, cv::Scalar(255, 100, 0), 1, cv::LINE_AA);
    }

    for (const auto& node : mesh.srcNodes) {
        cv::circle(viz, node, 2, cv::Scalar(0, 0, 255), -1);
    }

    cv::imwrite(outputPath, viz);

    return 0;
}
