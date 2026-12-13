
#include "HardwareConfig.h"
#include "GraphUtils.h"

#include <cassert>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <vector>

int main()
{
    try
    {
        // ==========================================
        // 1. HardwareConfig tests
        // ==========================================

        std::cerr << "\nCheckpoint 1: Starting HardwareConfig\n";

        ownhardware::HardwareConfig config(HARDWARE_CONFIG_PATH);

        std::cerr << "Checkpoint 2: HardwareConfig loaded\n";

        // Test HardwareConfig getters

        assert(config.getNumComputeUnits() == 8);
        assert(config.getNumPEsPerCU() == 4);
        assert(config.getTotalPES() == 32);
        assert(config.getNumDDR() == 4);
        assert(config.getMeshRows() == 2);
        assert(config.getMeshColumns() == 4);

        std::cerr << "Checkpoint 3: HardwareConfig tests passed\n";


        // ==========================================
        // 2. GraphUtils tests
        // ==========================================

        std::cerr << "\nCheckpoint 4: Constructing GraphUtils\n";

        ownhardware::GraphUtils graph(config);

        std::cerr << "Checkpoint 5: GraphUtils constructed\n";

        // Test coordinates

        assert((graph.getCoordinates(0) ==
                std::pair<uint32_t, uint32_t>{0, 0}));

        assert((graph.getCoordinates(6) ==
                std::pair<uint32_t, uint32_t>{1, 2}));

        // Test CU ID conversion

        assert(graph.getCUId(1, 2) == 6);

        // Test neighbours

        assert((graph.getNeighbours(5) ==
                std::vector<uint32_t>{1, 4, 6}));

        assert((graph.getNeighbours(0) ==
                std::vector<uint32_t>{4,1}));

        // Test areNeighbours

        assert(graph.areNeighbours(5, 6));
        assert(graph.areNeighbours(5, 1));
        assert(!graph.areNeighbours(0, 7));

        std::cerr << "Checkpoint 6: GraphUtils tests passed\n";


        // ==========================================
        // 3. Invalid input tests
        // ==========================================

        std::cerr << "\nCheckpoint 7: Testing invalid input\n";

        bool exception_caught = false;

        try
        {
            graph.getCoordinates(8);
        }
        catch (const std::out_of_range&)
        {
            exception_caught = true;
        }

        assert(exception_caught);

        std::cerr << "Checkpoint 8: Invalid input tests passed\n";


        // ==========================================
        // 4. Final result
        // ==========================================

        std::cout << "\nAll hardware tests passed!\n";
    }
    catch (const std::exception& e)
    {
        std::cerr << "\nEXCEPTION CAUGHT: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
