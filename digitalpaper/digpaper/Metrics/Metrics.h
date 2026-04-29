#ifndef METRICS_H
#define METRICS_H

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

namespace dp {
    class GeometryMetrics {
    public:
        static double getCurveStraightnessError(const std::vector<cv::Point2f>& curve);

        static double getOrthogonalityError(const std::vector<cv::Point2f>& top,
                                            const std::vector<cv::Point2f>& bottom,
                                            const std::vector<cv::Point2f>& left,
                                            const std::vector<cv::Point2f>& right);

        static void printReport(const std::vector<cv::Point2f>& top,
                                const std::vector<cv::Point2f>& bottom,
                                const std::vector<cv::Point2f>& left,
                                const std::vector<cv::Point2f>& right,
                                const std::string& stageName);
    };
}

#endif
