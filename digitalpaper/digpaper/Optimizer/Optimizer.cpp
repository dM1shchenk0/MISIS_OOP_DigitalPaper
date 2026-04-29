#include "Optimizer.h"

namespace dp {

    Mesh Optimizer::generateMesh(const std::vector<cv::Point2f>& top,
                                 const std::vector<cv::Point2f>& bottom,
                                 const std::vector<cv::Point2f>& left,
                                 const std::vector<cv::Point2f>& right,
                                 int cols, int rows, int outW, int outH) {

        Mesh mesh(rows + 1, cols + 1);

        auto getPtOnCurve = [](const std::vector<cv::Point2f>& curve, double t) {
            if (curve.empty()) return cv::Point2f(0.0f, 0.0f);
            double idx_f = t * (curve.size() - 1);
            int idx = (int)idx_f;
            double frac = idx_f - idx;
            if (idx >= (int)curve.size() - 1) return curve.back();
            return curve[idx] * (1.0f - (float)frac) + curve[idx + 1] * (float)frac;
        };

        cv::Point2f p00 = left.front();
        cv::Point2f p01 = left.back();
        cv::Point2f p10 = right.front();
        cv::Point2f p11 = right.back();

        mesh.srcNodes.reserve(mesh.rows * mesh.cols);
        mesh.dstNodes.reserve(mesh.rows * mesh.cols);

        for (int j = 0; j <= rows; j++) {
            double v = (double)j / rows;
            for (int i = 0; i <= cols; i++) {
                double u = (double)i / cols;

                cv::Point2f L_uv = getPtOnCurve(top, u) * (1.0f - (float)v) +
                                   getPtOnCurve(bottom, u) * (float)v;

                cv::Point2f M_uv = getPtOnCurve(left, v) * (1.0f - (float)u) +
                                   getPtOnCurve(right, v) * (float)u;

                cv::Point2f B_uv = p00 * (1.0f - (float)u) * (1.0f - (float)v) +
                                   p10 * (float)u * (1.0f - (float)v) +
                                   p01 * (1.0f - (float)u) * (float)v +
                                   p11 * (float)u * (float)v;

                cv::Point2f finalSrcNode = L_uv + M_uv - B_uv;

                mesh.srcNodes.push_back(finalSrcNode);
                mesh.dstNodes.push_back(cv::Point2f((float)u * outW, (float)v * outH));
            }
        }

        mesh.buildTriangles();

        return mesh;
    }
} // namespace dp