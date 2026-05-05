#ifndef METRICS_H
#define METRICS_H

#include <opencv2/opencv.hpp>
#include <vector>
#include <string>

namespace dp {
    class GeometryMetrics {
    public:

        /**
         * @brief Метод, который вычисляет метрику ошибки прямолинейности (степень отклонения кривой от идеальной прямой линии).
         * @param curve – вектор точек анализируемой границы (кривой).
         * @return double – числовое значение ошибки прямолинейности
         */
        static double getCurveStraightnessError(const std::vector<cv::Point2f>& curve);

        /**
        * @brief Метод, который оценивает ошибку ортогональности между найденными границами (насколько углы между границами близки к 90 градусам).
         * @param top – вектор точек верхней границы
         * @param bottom – вектор точек нижней границы
         * @param left – вектор точек левой границы
         * @param right – вектор точек правой границы
         * @return double – числовое значение ошибки ортогональности.
         */

        static double getOrthogonalityError(const std::vector<cv::Point2f>& top,
                                            const std::vector<cv::Point2f>& bottom,
                                            const std::vector<cv::Point2f>& left,
                                            const std::vector<cv::Point2f>& right);

        /**
         * @brief Метод, который выводит в консоль отчет по геометрическим метрикам документа на указанном этапе работы алгоритма.
         * @param top – вектор точек верхней границы
         * @param bottom – вектор точек нижней границы
         * @param left – вектор точек левой границы
         * @param right – вектор точек правой границы
         * @param stageName – строковое название текущего этапа обработки ("Исходное/Финальное")
         * @return Ничего (void).
         */

        static void printReport(const std::vector<cv::Point2f>& top,
                                const std::vector<cv::Point2f>& bottom,
                                const std::vector<cv::Point2f>& left,
                                const std::vector<cv::Point2f>& right,
                                const std::string& stageName);
    };
}

#endif
