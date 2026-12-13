#include "GraphUtils.h"
#include <stdexcept>
#include <utility> // keeping is best practice, but already in header file. so not kept also no problem.


namespace ownhardware {
GraphUtils::GraphUtils(const HardwareConfig& config)
    : mesh_rows(config.getMeshRows()),
      mesh_columns(config.getMeshColumns()),
      num_compute_units(config.getNumComputeUnits())
{
    // constructor body
    if (mesh_rows * mesh_columns != num_compute_units) {
        throw std::runtime_error("Mesh dimensions do not match the number of compute units.");
    }

}
std::pair<uint32_t, uint32_t> GraphUtils::getCoordinates(uint32_t cuid) const
{
    if (cuid >= num_compute_units){
        throw std::out_of_range("cu id out of range error");
    }
    return std::make_pair(cuid / mesh_columns, cuid % mesh_columns);
}

uint32_t GraphUtils::getCUId(uint32_t row, uint32_t column) const{
    if (row>=mesh_rows || column >= mesh_columns) {
        throw std::out_of_range("Row or column out of range error");
    }
    return row * mesh_columns + column;
}


std::vector<uint32_t> GraphUtils::getNeighbours(uint32_t cuid) const
{
    // get the row and column of given cuid
    auto [row, column] = getCoordinates(cuid);
    std::vector<uint32_t> neighbours;
     // Top neighbour
     if (row > 0){
        neighbours.push_back(getCUId(row-1, column));
        
     }
     // Bottom neighbour
     if (row +1 < mesh_rows){
        neighbours.push_back(getCUId(row+1, column));
     }
     // left neighbour
     if  (column > 0){
        neighbours.push_back(getCUId(row, column-1));
     }
     // right neighbour
     if (column +1 < mesh_columns){
        neighbours.push_back(getCUId(row, column+1));
     }
     return neighbours;

}


bool GraphUtils::areNeighbours(uint32_t cuid1 , uint32_t cuid2) const{
    // get all neighbours  of cu1
    std::vector<uint32_t> neighbours = getNeighbours(cuid1);
    for (uint32_t neighbour : neighbours){
        if (neighbour == cuid2){
            return true;
        }
    }
    return false;
}

}