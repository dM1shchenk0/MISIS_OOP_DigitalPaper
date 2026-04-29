#ifndef FEATURE_EXTRACTOR_H
#define FEATURE_EXTRACTOR_H

#include <opencv2/opencv.hpp>
#include <vector>

namespace dp {
    class FeatureExtractor {
    public:
        static bool getDocumentCurves(const cv::Mat& inputImg,
                                             std::vector<cv::Point2f>& topCurve,
                                             std::vector<cv::Point2f>& bottomCurve,
                                             std::vector<cv::Point2f>& leftCurve,
                                             std::vector<cv::Point2f>& rightCurve);
    };
}

#endif