#include "OreVeinShape.hpp"

namespace basalt::server::world::terrain::decoration {

void removeContainedSpheres(std::span<OreSphere> spheres) {
    for (std::size_t first = 0; first + 1 < spheres.size(); ++first) {
        if (spheres[first].radius <= 0.0) {
            continue;
        }
        for (std::size_t second = first + 1; second < spheres.size(); ++second) {
            if (spheres[second].radius <= 0.0) {
                continue;
            }
            const double dx = spheres[first].x - spheres[second].x;
            const double dy = spheres[first].y - spheres[second].y;
            const double dz = spheres[first].z - spheres[second].z;
            const double radiusDelta = spheres[first].radius - spheres[second].radius;
            if (radiusDelta * radiusDelta > dx * dx + dy * dy + dz * dz) {
                spheres[radiusDelta > 0.0 ? second : first].radius = -1.0;
            }
        }
    }
}

} // namespace basalt::server::world::terrain::decoration
