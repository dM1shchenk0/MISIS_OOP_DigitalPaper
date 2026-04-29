#ifndef UTILS_H
#define UTILS_H

#include <opencv2/opencv.hpp>
#include <vector>

namespace dp {

    class Utils {
    public:
        static cv::Mat enhanceDocument(const cv::Mat& src, bool colorMode = true);
    };

} // namespace dp

#endif