#ifndef OPTIMIZER_H
#define OPTIMIZER_H

#include <opencv2/opencv.hpp>
#include <vector>
#include "digpaper/Mesh/Mesh.h"

namespace dp {

    class Optimizer {
    public:
        static Mesh generateMesh(const std::vector<cv::Point2f>& top,
                                 const std::vector<cv::Point2f>& bottom,
                                 const std::vector<cv::Point2f>& left,
                                 const std::vector<cv::Point2f>& right,
                                 int cols, int rows,
                                 int outW, int outH);
    };

} // namespace dp

#endif