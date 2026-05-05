#ifndef FEATURE_EXTRACTOR_H
#define FEATURE_EXTRACTOR_H

#include <opencv2/opencv.hpp>
#include <vector>

namespace dp {
    class FeatureExtractor {
    public:

        /**
         * @brief Метод, который извлекает признаки и находит четыре граничные кривые документа на исходном изображении.
         * @param inputImg – входная матрица оригинального изображения.
         * @param topCurve – вектор точек для записи найденной верхней границы.
         * @param bottomCurve – вектор точек для записи найденной нижней границы.
         * @param leftCurve – вектор точек для записи найденной левой границы.
         * @param rightCurve – вектор точек для записи найденной правой границы.
         * @return True – если границы успешно найдены.
         * @return False – если на фото не удалось распознать документ.
         */
        static bool getDocumentCurves(const cv::Mat& inputImg,
                                             std::vector<cv::Point2f>& topCurve,
                                             std::vector<cv::Point2f>& bottomCurve,
                                             std::vector<cv::Point2f>& leftCurve,
                                             std::vector<cv::Point2f>& rightCurve);
    };
}

#endif