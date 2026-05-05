#ifndef MESH_H
#define MESH_H

#include <vector>
#include <opencv2/opencv.hpp>

namespace dp {
    struct Triangle {
        int v1, v2, v3;
    };

    class Mesh {
    public:
        int rows;
        int cols;
        std::vector<cv::Point2f> srcNodes;
        std::vector<cv::Point2f> dstNodes;
        std::vector<Triangle> triangles;

        /**
         * @brief Конструктор класса, инициализирующий структуру сетки с заданным количеством строк и столбцов.
         * @param r – количество строк в сетке.
         * @param c – количество столбцов в сетке.
         * @return Объект класса Mesh.
         */
        Mesh(int r, int c);

        /**
         * @brief Метод, который выполняет построение треугольников на основе узлов сетки для последующей трансформации изображения.
         * @param Нет.
         * @return Ничего (void).
         */
        void buildTriangles();
    };
}

#endif // MESH_H