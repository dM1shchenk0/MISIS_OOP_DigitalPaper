#ifndef DEWARPER_H
#define DEWARPER_H

#include <opencv2/opencv.hpp>
#include "digpaper/Mesh/Mesh.h"

namespace dp {
    class Dewarper {
    public:

        /**
         * @brief Метод, который устраняет геометрические искажения документа, трансформируя изображение по узлам заданной сетки.
         * @param src – входная матрица искаженного изображения
         * @param mesh – объект сетки (Mesh), содержащий исходные и целевые узлы для трансформации
         * @param outW – требуемая ширина выходного выровненного изображения
         * @param outH – требуемая высота выходного выровненного изображения
         * @return cv::Mat – матрица исправленного, плоского изображения документа.
         */
        static cv::Mat warp(const cv::Mat& src, const Mesh& mesh, int outW, int outH);

    private:
        static void warpTriangle(const cv::Mat& src, cv::Mat& dst,
                                 const std::vector<cv::Point2f>& srcTri,
                                 const std::vector<cv::Point2f>& dstTri);
    };
}

#endif