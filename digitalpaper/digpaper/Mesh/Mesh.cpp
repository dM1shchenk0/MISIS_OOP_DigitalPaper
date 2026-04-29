#include "digpaper/Mesh/Mesh.h"

namespace dp {
    Mesh::Mesh(int r, int c) : rows(r), cols(c) {}

    void Mesh::buildTriangles() {
        triangles.clear();
        for (int i = 0; i < rows - 1; ++i) {
            for (int j = 0; j < cols - 1; ++j) {
                int p1 = i * cols + j;
                int p2 = p1 + 1;
                int p3 = (i + 1) * cols + j;
                int p4 = p3 + 1;

                triangles.push_back({p1, p2, p3});
                triangles.push_back({p2, p4, p3});
            }
        }
    }
}