#include "FeatureExtractor.h"
#include <algorithm>

namespace dp {

    bool FeatureExtractor::getDocumentCurves(const cv::Mat& inputImg,
                                             std::vector<cv::Point2f>& topCurve,
                                             std::vector<cv::Point2f>& bottomCurve,
                                             std::vector<cv::Point2f>& leftCurve,
                                             std::vector<cv::Point2f>& rightCurve) {
        if (inputImg.empty()) return false;

        cv::Mat gray, blurred, outMask;
        cv::cvtColor(inputImg, gray, cv::COLOR_BGR2GRAY);
        cv::GaussianBlur(gray, blurred, cv::Size(5, 5), 0);
        cv::threshold(blurred, outMask, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);

        cv::Mat kernel = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(5, 5));
        cv::morphologyEx(outMask, outMask, cv::MORPH_CLOSE, kernel);

        std::vector<std::vector<cv::Point>> contours;
        cv::findContours(outMask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_NONE);

        if (contours.empty()) return false;

        std::sort(contours.begin(), contours.end(), [](const auto& a, const auto& b) {
            return cv::contourArea(a) > cv::contourArea(b);
        });
        const auto& docContour = contours[0];

        int id_tl = 0, id_tr = 0, id_br = 0, id_bl = 0;
        float minSum = 1e10, maxSum = -1e10, minDiff = 1e10, maxDiff = -1e10;

        for (int i = 0; i < docContour.size(); i++) {
            float x = (float)docContour[i].x, y = (float)docContour[i].y;
            if (x + y < minSum) { minSum = x + y; id_tl = i; }
            if (x + y > maxSum) { maxSum = x + y; id_br = i; }
            if (y - x < minDiff) { minDiff = y - x; id_tr = i; }
            if (y - x > maxDiff) { maxDiff = y - x; id_bl = i; }
        }

        cv::Point2f tl = docContour[id_tl];
        cv::Point2f tr = docContour[id_tr];
        cv::Point2f br = docContour[id_br];
        cv::Point2f bl = docContour[id_bl];

        std::vector<int> corners = {id_tl, id_tr, id_br, id_bl};
        std::sort(corners.begin(), corners.end());

        std::vector<std::vector<cv::Point2f>> segments(4);
        for(int k = 0; k < 4; k++) {
            int start = corners[k];
            int end = corners[(k + 1) % 4];

            if (start < end) {
                for (int i = start; i <= end; i++) segments[k].push_back(docContour[i]);
            } else {
                for (int i = start; i < docContour.size(); i++) segments[k].push_back(docContour[i]);
                for (int i = 0; i <= end; i++) segments[k].push_back(docContour[i]);
            }
        }

        auto isMatch = [](const cv::Point2f& p, const cv::Point2f& target) { return p == target; };

        for (auto& seg : segments) {
            cv::Point2f p1 = seg.front();
            cv::Point2f p2 = seg.back();

            if ((isMatch(p1, tl) && isMatch(p2, tr)) || (isMatch(p1, tr) && isMatch(p2, tl))) {
                topCurve = seg;
                if (isMatch(p1, tr)) std::reverse(topCurve.begin(), topCurve.end());
            }
            else if ((isMatch(p1, bl) && isMatch(p2, br)) || (isMatch(p1, br) && isMatch(p2, bl))) {
                bottomCurve = seg;
                if (isMatch(p1, br)) std::reverse(bottomCurve.begin(), bottomCurve.end());
            }
            else if ((isMatch(p1, tl) && isMatch(p2, bl)) || (isMatch(p1, bl) && isMatch(p2, tl))) {
                leftCurve = seg;
                if (isMatch(p1, bl)) std::reverse(leftCurve.begin(), leftCurve.end()); // Направление: TL -> BL
            }
            else if ((isMatch(p1, tr) && isMatch(p2, br)) || (isMatch(p1, br) && isMatch(p2, tr))) {
                rightCurve = seg;
                if (isMatch(p1, br)) std::reverse(rightCurve.begin(), rightCurve.end()); // Направление: TR -> BR
            }
        }

        auto reduceCurve = [](std::vector<cv::Point2f>& curve, int step = 10) {
            if (curve.empty()) return;
            std::vector<cv::Point2f> reduced;
            for (size_t i = 0; i < curve.size(); i += step) {
                reduced.push_back(curve[i]);
            }
            if (curve.back() != reduced.back()) reduced.push_back(curve.back());
            curve = reduced;
        };

        reduceCurve(topCurve); reduceCurve(bottomCurve);
        reduceCurve(leftCurve); reduceCurve(rightCurve);

        return true;
    }

} // namespace dp