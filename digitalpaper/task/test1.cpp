#include <iostream>
#include <vector>
#include <opencv2/opencv.hpp>
#include <digpaper/FeatureExtractor/FeatureExtractor.h>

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
        std::cerr << inputPath << std::endl;
        return -1;
    }

    std::vector<cv::Point2f> topCurve, bottomCurve, leftCurve, rightCurve;

    bool success = dp::FeatureExtractor::getDocumentCurves(
        image,
        topCurve,
        bottomCurve,
        leftCurve,
        rightCurve
    );

    if (!success) {
        std::cerr << "erore" << std::endl;
        return -1;
    }

    std::cout << "Top: " << topCurve.size() << ", Bottom: " << bottomCurve.size()
              << ", Left: " << leftCurve.size() << ", Right: " << rightCurve.size() << std::endl;

    cv::Mat resultImage = image.clone();

    for (const auto& pt : topCurve)    cv::circle(resultImage, pt, 5, cv::Scalar(0, 0, 255), -1);     // Красный - Верх
    for (const auto& pt : bottomCurve) cv::circle(resultImage, pt, 5, cv::Scalar(0, 255, 0), -1);     // Зеленый - Низ
    for (const auto& pt : leftCurve)   cv::circle(resultImage, pt, 5, cv::Scalar(255, 0, 0), -1);     // Синий - Лево
    for (const auto& pt : rightCurve)  cv::circle(resultImage, pt, 5, cv::Scalar(0, 255, 255), -1);   // Желтый - Право

    cv::imwrite(outputPath, resultImage);
    return 0;
}