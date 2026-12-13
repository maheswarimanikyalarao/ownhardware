// Our hardware architecture has 8 Compute Units connected through a 2D mesh topology.
// We need utilities to represent and work with this topology.
// like identifying coordinates of a CU. Convert a CU ID into its mesh coordinates. Finding neighbour CUs. Determine whether two CUs are directly connected.
// for 8 compute units , lets use a 4 x 2 mesh.
// Graph Utils will interpret our 2D mesh architecture and provide graph-related operations.
// It will receive a HardwareConfig object and obtain the mesh dimensions from it.

#ifndef GRAPH_UTILS_H
#define GRAPH_UTILS_H

#include "HardwareConfig.h"
#include "HardwareTypes.h"
#include <cstdint>
#include <vector>
#include <utility>

namespace ownhardware{
    class GraphUtils{
        private:
            uint32_t mesh_rows;
            uint32_t mesh_columns;
            uint32_t num_compute_units;
        public:
            explicit GraphUtils(const HardwareConfig& config);

            // convert CU id into mesh coordinates.
            std::pair<uint32_t, uint32_t> getCoordinates(
                uint32_t cuid
            ) const;
            // converts mesh coordinates into cu id
            uint32_t getCUId(
                uint32_t row, 
                uint32_t column
            ) const;

            // get directly connected neighbouring cus.
            std::vector<uint32_t> getNeighbours(
                uint32_t cuid
            ) const;
            
            // Check whether two CUs are directly connected.
            bool areNeighbours(
                uint32_t cuid1, 
                uint32_t cuid2
            ) const;
    };
}
#endif 