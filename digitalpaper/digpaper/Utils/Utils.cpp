#include "Utils.h"
#include <iostream>
#include <algorithm>

namespace dp {

    cv::Mat Utils::enhanceDocument(const cv::Mat& src, bool colorMode) {
        if (src.empty()) return src;

        cv::Mat result;

        if (colorMode) {
            int blurSize = (src.cols / 7) | 1;
            if (blurSize < 11) blurSize = 11;

            cv::Mat bg;
            cv::GaussianBlur(src, bg, cv::Size(blurSize, blurSize), 0);

            cv::divide(src, bg, result, 255.0);
        } else {
            cv::Mat gray;
            if (src.channels() == 3) cv::cvtColor(src, gray, cv::COLOR_BGR2GRAY);
            else gray = src.clone();

            int blockSize = (src.cols / 20) | 1;
            if (blockSize < 11) blockSize = 11;

            cv::adaptiveThreshold(gray, result, 255,
                                  cv::ADAPTIVE_THRESH_GAUSSIAN_C,
                                  cv::THRESH_BINARY, blockSize, 10);
        }

        return result;
    }

} // namespace dp