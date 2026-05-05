#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include <opencv2/opencv.hpp>
#include <vector>
#include "digpaper/Mesh/Mesh.h"

namespace dp {

    class Optimizer {
    public:

        /**
         * @brief Метод, который генерирует оптимизированную сетку (Mesh) на основе четырех кривых границ документа для последующего выравнивания.
         * @param top – вектор точек верхней границы.
         * @param bottom – вектор точек нижней границы.
         * @param left – вектор точек левой границы.
         * @param right – вектор точек правой границы.
         * @param cols – количество столбцов генерируемой сетки.
         * @param rows – количество строк генерируемой сетки.
         * @param outW – ширина целевого изображения.
         * @param outH – высота целевого изображения.
         * @return Mesh – объект оптимизированной двумерной сетки.
         */
        static Mesh generateMesh(const std::vector<cv::Point2f>& top,
                                 const std::vector<cv::Point2f>& bottom,
                                 const std::vector<cv::Point2f>& left,
                                 const std::vector<cv::Point2f>& right,
                                 int cols, int rows,
                                 int outW, int outH);
    };

} // namespace dp

#endif