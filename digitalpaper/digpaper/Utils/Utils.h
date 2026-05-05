#ifndef UTILS_H
#define UTILS_H

#include <opencv2/opencv.hpp>
#include <vector>

namespace dp {

    class Utils {
    public:
        /**
         * @brief Метод, который выполняет предварительную обработку и улучшение визуального качества изображения документа.
         * @param src – входная матрица оригинального изображения.
         * @param colorMode – логический флаг, указывающий на использование цветного режима (true) или оттенков серого (false).
         * @return cv::Mat – матрица улучшенного изображения.
         */
        static cv::Mat enhanceDocument(const cv::Mat& src, bool colorMode = true);
    };

} // namespace dp

#endif