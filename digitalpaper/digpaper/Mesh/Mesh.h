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

        Mesh(int r, int c);

        void buildTriangles();
    };
}

#endif // MESH_H