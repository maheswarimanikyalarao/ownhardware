// this file defines the fundamental data types used by the hardware.
#ifndef HARDWARE_TYPES_H
#define HARDWARE_TYPES_H

#include <cstdint>
namespace ownhardware {
    // Types of memory available for our architecture.
    enum class MemoryType : uint8_t{
        CUSRAM, // Custom RAM
        DDR,   // DDR Memory
        Unknown // Unknown memory type
    };
    // Types of hardware nodes in the golbal topology.
    enum class HardwareNodeType : uint8_t{
        ComputeUnit,
        DDR,
        Unknown
    };
    // Supported hardware Topology.
    enum class TopologyType : uint8_t{
        Mesh2d
    };
    // Represents a coordinate in the 2d mesh.
    struct Coordinate
    {
        uint32_t row = 0;
        uint32_t col = 0;
    };

} // namespace ownhardware

#endif // HARDWARE_TYPES_H
