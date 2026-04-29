#include "Metrics.h"
#include <cmath>
#include <iostream>

namespace dp {

    double GeometryMetrics::getCurveStraightnessError(const std::vector<cv::Point2f>& curve) {
        if (curve.size() < 3) return 0.0;

        cv::Point2f p1 = curve.front();
        cv::Point2f p2 = curve.back();
        double length = cv::norm(p1 - p2);
        if (length == 0) return 0.0;

        double maxDist = 0.0;
        for (const auto& pt : curve) {
            double dist = std::abs((p2.x - p1.x) * (p1.y - pt.y) - (p1.x - pt.x) * (p2.y - p1.y)) / length;
            if (dist > maxDist) maxDist = dist;
        }
        return maxDist;
    }

    double GeometryMetrics::getOrthogonalityError(const std::vector<cv::Point2f>& top,
                                                  const std::vector<cv::Point2f>& bottom,
                                                  const std::vector<cv::Point2f>& left,
                                                  const std::vector<cv::Point2f>& right) {
        if (top.empty() || bottom.empty() || left.empty() || right.empty()) return -1.0;

        cv::Point2f tl = top.front();
        cv::Point2f tr = top.back();
        cv::Point2f br = bottom.back();
        cv::Point2f bl = bottom.front();

        auto calcAngle = [](cv::Point2f p1, cv::Point2f p2, cv::Point2f p0) {
            double dot = (p1.x - p0.x) * (p2.x - p0.x) + (p1.y - p0.y) * (p2.y - p0.y);
            double cross = (p1.x - p0.x) * (p2.y - p0.y) - (p1.y - p0.y) * (p2.x - p0.x);
            return std::atan2(std::abs(cross), dot) * 180.0 / CV_PI;
        };

        double errTL = std::abs(calcAngle(tr, bl, tl) - 90.0);
        double errTR = std::abs(calcAngle(tl, br, tr) - 90.0);
        double errBR = std::abs(calcAngle(tr, bl, br) - 90.0);
        double errBL = std::abs(calcAngle(tl, br, bl) - 90.0);

        return (errTL + errTR + errBR + errBL) / 4.0;
    }

    void GeometryMetrics::printReport(const std::vector<cv::Point2f>& top,
                                      const std::vector<cv::Point2f>& bottom,
                                      const std::vector<cv::Point2f>& left,
                                      const std::vector<cv::Point2f>& right,
                                      const std::string& stageName) {
        std::cout << "Orthogonality error (deviation from 90): " << getOrthogonalityError(top, bottom, left, right) << std::endl;
        std::cout << "TOP curve straightness error:    " << getCurveStraightnessError(top) << " px" << std::endl;
        std::cout << "BOTTOM curve straightness error: " << getCurveStraightnessError(bottom) << " px" << std::endl;
        std::cout << "LEFT curve straightness error:   " << getCurveStraightnessError(left) << " px" << std::endl;
        std::cout << "RIGHT curve straightness error:  " << getCurveStraightnessError(right) << " px\n" << std::endl;
    }

} // namespace dp