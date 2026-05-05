#include <iostream>
#include <opencv2/opencv.hpp>
#include "digpaper/FeatureExtractor/FeatureExtractor.h"
#include "digpaper/Optimizer/Optimizer.h"
#include "digpaper/Mesh/Mesh.h"
#include "digpaper/Dewarper/Dewarper.h"
#include "digpaper/Utils/Utils.h"
#include "digpaper/Metrics/Metrics.h"

int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Error: Invalid number of arguments." << std::endl;
        std::cerr << "Usage: " << argv[0] << " <input_path> <output_path>" << std::endl;
        return -1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = argv[2];

    cv::Mat image = cv::imread(inputPath);
    if (image.empty()) return -1;

    std::vector<cv::Point2f> t, b, l, r;
    int targetW = 1000;
    int targetH = 1400;
    dp::FeatureExtractor::getDocumentCurves(image, t, b, l, r);

    dp::Mesh mesh = dp::Optimizer::generateMesh(t, b, l, r, 25, 25, targetW, targetH );

    cv::Mat flatDoc = dp::Dewarper::warp(image, mesh, targetW, targetH);
    cv::Mat enhancedDoc = dp::Utils::enhanceDocument(flatDoc, true);

    cv::imwrite(outputPath, enhancedDoc);

    return 0;

}
