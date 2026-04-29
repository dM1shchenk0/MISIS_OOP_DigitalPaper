#include <iostream>
#include <opencv2/opencv.hpp>
#include "digpaper/FeatureExtractor/FeatureExtractor.h"
#include "digpaper/Optimizer/Optimizer.h"
#include "digpaper/Mesh/Mesh.h"
#include "digpaper/Dewarper/Dewarper.h"
#include "digpaper/Utils/Utils.h"
#include "digpaper/Metrics/Metrics.h"

int main() {
    std::string inputPath = "C:/Users/slygr/CLionProjects/DigitalPaper/digitalpaper/data/input/1933x2386.jpg";
    cv::Mat image = cv::imread(inputPath);
    if (image.empty()) return -1;

    std::vector<cv::Point2f> t, b, l, r;
    int targetW = 1000;
    int targetH = 1400;
    dp::FeatureExtractor::getDocumentCurves(image, t, b, l, r);

    dp::Mesh mesh = dp::Optimizer::generateMesh(t, b, l, r, 25, 25, targetW, targetH );

    cv::Mat flatDoc = dp::Dewarper::warp(image, mesh, targetW, targetH);
    cv::Mat enhancedDoc = dp::Utils::enhanceDocument(flatDoc, true);

    cv::imwrite("C:/Users/slygr/CLionProjects/DigitalPaper/digitalpaper/data/results/resultest36.jpg", enhancedDoc);


}
