// This file implements the declarationss in HardwareConfig.h
#include "HardwareConfig.h"
#include <stdexcept>

namespace ownhardware {
    HardwareConfig::HardwareConfig(const std::filesystem::path& file_path)
        : architecture_file_path(file_path)
        {
            // constructor body
            try
            {
                doc = YAML::LoadFile(architecture_file_path.string());

                // Read hardware configuration values.
                num_compute_units = 
                doc["hardware"]["compute"]["compute_units"].as<uint32_t>();
                // converted the yaml value into a cpp integer.
                // the yaml value 8 is converted into a cpp uint32_t.
                num_pes_per_cu = 
                doc["hardware"]["compute"]["processing_elements_per_cu"].as<uint32_t>();
                num_ddr = 
                doc["hardware"]["memory"]["ddr_count"].as<uint32_t>();
                mesh_rows = 
                doc["hardware"]["topology"]["rows"].as<uint32_t>();
                mesh_columns = 
                doc["hardware"]["topology"]["columns"].as<uint32_t>();

                 


            }
            catch (const YAML::Exception& e)
            {
                throw std::runtime_error("Failed to load hardware configuration:" +
                architecture_file_path.string() +
                ".Reason:" + e.what() );
            }
            // Validate hardware configuration.
            if (num_compute_units == 0 ||
                num_pes_per_cu == 0 || 
                num_ddr == 0)
            {
                throw std::runtime_error("Invalid hardware configuration in file:" +
                architecture_file_path.string() +
                ". Reason: One or more hardware parameters are zero.");
            }
            if (mesh_rows ==0 || mesh_columns == 0){
                throw std::runtime_error("Invalid hardware configuration in file:" +
                architecture_file_path.string() +
                ". Reason: Mesh dimensions cannot be zero.");
            }
            if (mesh_rows * mesh_columns != num_compute_units){
                throw std::runtime_error("Invalid hardware configuration in file:" +
                architecture_file_path.string() +
                ". Reason: Mesh dimensions do not match the number of compute units.");
            }
            
        } // constructor ended
    uint32_t HardwareConfig::getNumComputeUnits() const
    {
        return num_compute_units;
    }
    uint32_t HardwareConfig::getNumPEsPerCU() const
    {
        return num_pes_per_cu;
    }
    uint32_t HardwareConfig::getTotalPES() const
    {
        return num_compute_units * num_pes_per_cu;
    }
    uint32_t HardwareConfig::getNumDDR() const
    {
        return num_ddr;
    }
    uint32_t HardwareConfig::getMeshRows() const
    {
        return mesh_rows;
    }
    uint32_t HardwareConfig::getMeshColumns() const
    {
        return mesh_columns;
    }
} // namespace ownhardware

