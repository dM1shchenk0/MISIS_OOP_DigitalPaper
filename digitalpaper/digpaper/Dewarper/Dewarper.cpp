#include "Dewarper.h"

namespace dp {

    cv::Mat Dewarper::warp(const cv::Mat& src, const Mesh& mesh, int outW, int outH) {
        cv::Mat dst = cv::Mat::zeros(outH, outW, src.type());

        for (const auto& tri : mesh.triangles) {
            std::vector<cv::Point2f> srcTri = { mesh.srcNodes[tri.v1], mesh.srcNodes[tri.v2], mesh.srcNodes[tri.v3] };
            std::vector<cv::Point2f> dstTri = { mesh.dstNodes[tri.v1], mesh.dstNodes[tri.v2], mesh.dstNodes[tri.v3] };

            warpTriangle(src, dst, srcTri, dstTri);
        }
        return dst;
    }

    void Dewarper::warpTriangle(const cv::Mat& src, cv::Mat& dst,
                                 const std::vector<cv::Point2f>& srcTri,
                                 const std::vector<cv::Point2f>& dstTri) {

        cv::Rect srcRect = cv::boundingRect(srcTri);
        cv::Rect dstRect = cv::boundingRect(dstTri);

        cv::Rect srcBounds(0, 0, src.cols, src.rows);
        cv::Rect dstBounds(0, 0, dst.cols, dst.rows);

        srcRect = srcRect & srcBounds;
        dstRect = dstRect & dstBounds;

        if (srcRect.width <= 0 || srcRect.height <= 0 || dstRect.width <= 0 || dstRect.height <= 0) {
            return;
        }

        std::vector<cv::Point2f> srcTriCropped, dstTriCropped;
        std::vector<cv::Point> dstTriInt;
        for (int i = 0; i < 3; i++) {
            srcTriCropped.push_back(cv::Point2f(srcTri[i].x - srcRect.x, srcTri[i].y - srcRect.y));
            dstTriCropped.push_back(cv::Point2f(dstTri[i].x - dstRect.x, dstTri[i].y - dstRect.y));
            dstTriInt.push_back(cv::Point((int)(dstTri[i].x - dstRect.x), (int)(dstTri[i].y - dstRect.y)));
        }

        cv::Mat mask = cv::Mat::zeros(dstRect.height, dstRect.width, CV_8U);
        cv::fillConvexPoly(mask, dstTriInt, cv::Scalar(255));

        try {
            cv::Mat warpMat = cv::getAffineTransform(srcTriCropped, dstTriCropped);

            cv::Mat srcPatch = src(srcRect);
            cv::Mat warpedPatch;
            cv::warpAffine(srcPatch, warpedPatch, warpMat, dstRect.size(), cv::INTER_LINEAR, cv::BORDER_REFLECT_101);

            warpedPatch.copyTo(dst(dstRect), mask);
        } catch (const cv::Exception& e) {

            return;
        }
    }
}