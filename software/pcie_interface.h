#pragma once
#include <string>
#include <vector>
#include <cstdint>

struct PcieInterface {
    virtual ~PcieInterface() = default;
    virtual bool connect(const std::string &host, int port) = 0;
    virtual bool write_mem(uint32_t addr, const std::vector<uint8_t>& data) = 0;
    virtual bool read_mem(uint32_t addr, std::vector<uint8_t>& data, uint32_t len) = 0;
    virtual bool write_reg(uint32_t addr, uint32_t value) = 0;
    virtual bool read_reg(uint32_t addr, uint32_t &value) = 0;
};

// Factory
PcieInterface* make_sim_backend();
PcieInterface* make_hw_backend(); // TODO: implement hw backend for real PCIe BAR mmap + kernel driver
