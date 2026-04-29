#ifndef DEWARPER_H
#define DEWARPER_H

#include <opencv2/opencv.hpp>
#include "digpaper/Mesh/Mesh.h"

namespace dp {
    class Dewarper {
    public:
        static cv::Mat warp(const cv::Mat& src, const Mesh& mesh, int outW, int outH);

    private:
        static void warpTriangle(const cv::Mat& src, cv::Mat& dst,
                                 const std::vector<cv::Point2f>& srcTri,
                                 const std::vector<cv::Point2f>& dstTri);
    };
}

#endif